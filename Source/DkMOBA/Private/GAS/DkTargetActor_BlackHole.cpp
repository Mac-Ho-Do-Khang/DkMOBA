#include "GAS/DkTargetActor_BlackHole.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

ADkTargetActor_BlackHole::ADkTargetActor_BlackHole()
{
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	SetRootComponent(RootSceneComponent);

	DetectionSphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphereComponent"));
	DetectionSphereComponent->SetupAttachment(GetRootComponent());
	DetectionSphereComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	DetectionSphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECollisionResponse::ECR_Overlap);
	DetectionSphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ADkTargetActor_BlackHole::OnNewActorInRange);
	DetectionSphereComponent->OnComponentEndOverlap.AddDynamic(this, &ADkTargetActor_BlackHole::OnActorOutOfRange);

	VisualEffectComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("VisualEffectComponent"));
	VisualEffectComponent->SetupAttachment(GetRootComponent());

	bReplicates = true;
	ShouldProduceTargetDataOnServer = true;
	PrimaryActorTick.bCanEverTick = true;
}

void ADkTargetActor_BlackHole::ConfigureBlackHole(float InRange, float InPullSpeed, float InDuration, const FGenericTeamId& InTeamId)
{
	BlackHoleRadius = InRange;
	DetectionSphereComponent->SetSphereRadius(BlackHoleRadius);
	BlackHolePullSpeed = InPullSpeed;
	BlackHoleDuration = InDuration;
	SetGenericTeamId(InTeamId);
}

void ADkTargetActor_BlackHole::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkTargetActor_BlackHole, TeamId);
	DOREPLIFETIME_CONDITION_NOTIFY(ADkTargetActor_BlackHole, BlackHoleRadius, COND_None, REPNOTIFY_Always);
}

void ADkTargetActor_BlackHole::StartTargeting(UGameplayAbility* Ability)
{
	Super::StartTargeting(Ability);

	UWorld* World{ GetWorld() };
	if (World)
	{
		World->GetTimerManager().SetTimer(
			BlackHoleDurationTimerHandle, this, &ADkTargetActor_BlackHole::StopBlackHole, BlackHoleDuration
		);
	}
}

void ADkTargetActor_BlackHole::Tick(float DeltaTime)
{
	if (HasAuthority())
	{
		for (const TPair<AActor*, UNiagaraComponent*>& ActorVFX : PulledActorsToVisualEffectMap)
		{
			AActor* TargetActor{ ActorVFX.Key };
			UNiagaraComponent* NiagaraComponent{ ActorVFX.Value };
			
			FVector PullDirection{ (GetActorLocation() - TargetActor->GetActorLocation()).GetSafeNormal() };
			TargetActor->SetActorLocation(TargetActor->GetActorLocation() + PullDirection * BlackHolePullSpeed * DeltaTime);

			if (NiagaraComponent)
			{
				NiagaraComponent->SetVariablePosition(PullVisualEffectOriginVariableName, VisualEffectComponent->GetComponentLocation());
			}
		}
	}
}

void ADkTargetActor_BlackHole::ConfirmTargetingAndContinue()
{
	StopBlackHole();
}

void ADkTargetActor_BlackHole::CancelTargeting()
{
	StopBlackHole();
	Super::CancelTargeting();
}

void ADkTargetActor_BlackHole::OnNewActorInRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex,
	bool                 bFromSweep,
	const FHitResult&    SweepResult)
{
	TryAddAffectedTargetActor(OtherActor);
}

void ADkTargetActor_BlackHole::OnActorOutOfRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex)
{
	RemoveAffectedTargetActor(OtherActor);
}

void ADkTargetActor_BlackHole::OnRep_BlackHoleRange()
{
	DetectionSphereComponent->SetSphereRadius(BlackHoleRadius);
}

void ADkTargetActor_BlackHole::TryAddAffectedTargetActor(AActor* TargetActor)
{
	if (!TargetActor || PulledActorsToVisualEffectMap.Contains(TargetActor))
	{
		return;
	}

	if (GetTeamAttitudeTowards(*TargetActor) != ETeamAttitude::Hostile)
	{
		return;
	}

	UNiagaraComponent* NiagaraComponent{};
	if (PullVisualEffect)
	{
		NiagaraComponent = UNiagaraFunctionLibrary::SpawnSystemAttached(
			PullVisualEffect,
			TargetActor->GetRootComponent(),
			NAME_None,
			FVector::ZeroVector,
			FRotator::ZeroRotator,
			EAttachLocation::KeepRelativeOffset,
			false
		);

		if (IsValid(NiagaraComponent))
		{
			NiagaraComponent->SetVariablePosition(PullVisualEffectOriginVariableName, VisualEffectComponent->GetComponentLocation());
		}
	}

	PulledActorsToVisualEffectMap.Add(TargetActor, NiagaraComponent);
}

void ADkTargetActor_BlackHole::RemoveAffectedTargetActor(AActor* TargetActor)
{
	if (!TargetActor)
	{
		return;
	}

	if (PulledActorsToVisualEffectMap.Contains(TargetActor))
	{
		UNiagaraComponent* NiagaraComponent{};
		PulledActorsToVisualEffectMap.RemoveAndCopyValue(TargetActor, NiagaraComponent);
		if (IsValid(NiagaraComponent))
		{
			NiagaraComponent->DestroyComponent();
		}
	}
}

void ADkTargetActor_BlackHole::StopBlackHole()
{
	TArray<TWeakObjectPtr<AActor>> AffectedActors;

	for (const TPair<AActor*, UNiagaraComponent*>& ActorVFX : PulledActorsToVisualEffectMap)
	{
		AActor* TargetActor{ ActorVFX.Key };
		UNiagaraComponent* NiagaraComponent{ ActorVFX.Value };

		AffectedActors.Add(TargetActor);
		if (IsValid(NiagaraComponent))
		{
			NiagaraComponent->DestroyComponent();
		}
	}

	FGameplayAbilityTargetData_ActorArray* TargetActorArray{ new FGameplayAbilityTargetData_ActorArray() };
	TargetActorArray->SetActors(AffectedActors);
	FGameplayAbilityTargetData_SingleTargetHit* BlowUpLocation{ new FGameplayAbilityTargetData_SingleTargetHit() };
	BlowUpLocation->HitResult.ImpactPoint = GetActorLocation();

	// Contain two information: (1) the actors affected by the black hole, and (2) the location of the black hole itself for damage application.
	FGameplayAbilityTargetDataHandle TargetDataHandle;
	TargetDataHandle.Add(TargetActorArray);
	TargetDataHandle.Add(BlowUpLocation);
	TargetDataReadyDelegate.Broadcast(TargetDataHandle);
}
