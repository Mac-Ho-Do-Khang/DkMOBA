#include "GAS/DkTargetActor_Line.h"
#include "Abilities/GameplayAbility.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "DkMOBA/DkMOBA.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "NiagaraComponent.h"

ADkTargetActor_Line::ADkTargetActor_Line()
{
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	SetRootComponent(RootSceneComponent);

	VisualEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("VisualEffectComponent"));
	VisualEffectComponent->SetupAttachment(RootSceneComponent);

	CollisionDetectingComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionDetectingComponent"));
	CollisionDetectingComponent->SetupAttachment(RootSceneComponent);
	CollisionDetectingComponent->SetCollisionResponseToChannel(ECC_DkSpringArm, ECollisionResponse::ECR_Ignore);

	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	ShouldProduceTargetDataOnServer = true;

	AvatarActor = nullptr;
}

void ADkTargetActor_Line::ConfirmTargetingAndContinue()
{
}

void ADkTargetActor_Line::ConfigureTargetSettings(
	float          NewRange,
	float          NewRadius,
	float          NewTargetingInterval,
	FGenericTeamId OwnerTeamId,
	bool           bShouldDrawDebug)
{
	Range = NewRange;
	Radius = NewRadius;
	TargetingInterval = NewTargetingInterval;
	SetGenericTeamId(OwnerTeamId);
	bDrawDebug = bShouldDrawDebug;
	CollisionDetectingComponent->SetSphereRadius(Radius);
}

void ADkTargetActor_Line::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkTargetActor_Line, Range);
	DOREPLIFETIME(ADkTargetActor_Line, Radius);
	DOREPLIFETIME(ADkTargetActor_Line, TeamId);
	DOREPLIFETIME(ADkTargetActor_Line, AvatarActor);
}

void ADkTargetActor_Line::StartTargeting(UGameplayAbility* Ability)
{
	Super::StartTargeting(Ability);

	if (!OwningAbility)
	{
		return;
	}

	AvatarActor = OwningAbility->GetAvatarActorFromActorInfo();
	
	if (HasAuthority())
	{
		GetWorldTimerManager().SetTimer(
			TargetingTimerHandle,
			this,
			&ADkTargetActor_Line::CheckForTargetsAndReport,
			TargetingInterval,
			true
		);
	}
}

void ADkTargetActor_Line::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UpdateTargetTrace();
}

void ADkTargetActor_Line::BeginDestroy()
{
	if (GetWorld() && TargetingTimerHandle.IsValid())
	{
		GetWorldTimerManager().ClearTimer(TargetingTimerHandle);
	}

	Super::BeginDestroy();
}

void ADkTargetActor_Line::CheckForTargetsAndReport()
{
	if (!HasAuthority())
	{
		return;
	}

	TSet<AActor*> OverlappingActorsSet;
	CollisionDetectingComponent->GetOverlappingActors(OverlappingActorsSet);

	TArray<TWeakObjectPtr<AActor>> OverlappingActors;
	for (AActor* Actor : OverlappingActorsSet)
	{
		if (ShouldReportActorAsTarget(Actor))
		{
			OverlappingActors.Add(Actor);
		}
	}

	FGameplayAbilityTargetData_ActorArray* TargetDataActorArray{ new FGameplayAbilityTargetData_ActorArray() };
	TargetDataActorArray->SetActors(OverlappingActors);
	FGameplayAbilityTargetDataHandle TargetDataHandle;
	TargetDataHandle.Add(TargetDataActorArray);
	TargetDataReadyDelegate.Broadcast(TargetDataHandle);
}

void ADkTargetActor_Line::UpdateTargetTrace()
{
	FVector ViewLocation{ GetActorLocation() };
	FRotator ViewRotation{ GetActorRotation() };
	if (AvatarActor)
	{
		AvatarActor->GetActorEyesViewPoint(ViewLocation, ViewRotation);
	}

	FVector LookEndPoint{ ViewLocation + ViewRotation.Vector() * 100000.f };
	FRotator LookDirection{ UKismetMathLibrary::FindLookAtRotation(ViewLocation, LookEndPoint) };
	SetActorRotation(LookDirection);

	FVector SweepEndLocation{ ViewLocation + LookDirection.Vector() * Range };

	TArray<FHitResult> HitResults;

	FCollisionQueryParams CollisionQueryParams;
	CollisionQueryParams.AddIgnoredActor(AvatarActor);
	CollisionQueryParams.AddIgnoredActor(this);

	FCollisionResponseParams CollisionResponseParams{ ECR_Overlap };

	GetWorld()->SweepMultiByChannel(
		HitResults,
		GetActorLocation(),
		SweepEndLocation,
		FQuat::Identity,
		ECC_WorldDynamic,
		FCollisionShape::MakeSphere(Radius),
		CollisionQueryParams,
		CollisionResponseParams
	);

	FVector LineEndLocation{ SweepEndLocation };
	float LineRange{ Range };

	for (const FHitResult& HitResult : HitResults)
	{
		if (HitResult.GetActor())
		{
			if (GetTeamAttitudeTowards(*HitResult.GetActor()) != ETeamAttitude::Friendly)
			{
				LineEndLocation = HitResult.ImpactPoint;
				LineRange = FVector::Distance(GetActorLocation(), LineEndLocation);
				break; // Stop at the first non-friendly hit
			}
		}
	}

	CollisionDetectingComponent->SetWorldLocation(LineEndLocation);
	if (VisualEffectComponent)
	{
		VisualEffectComponent->SetFloatParameter(LengthVisualEffectParameterName, LineRange / 100 /* m -> cm */);
	}
}

bool ADkTargetActor_Line::ShouldReportActorAsTarget(const AActor* ActorToCheck) const
{
	if (!ActorToCheck || ActorToCheck == AvatarActor || ActorToCheck == this)
	{
		return false;
	}

	if (GetTeamAttitudeTowards(*ActorToCheck) != ETeamAttitude::Hostile)
	{
		return false;
	}

	return true;
}
