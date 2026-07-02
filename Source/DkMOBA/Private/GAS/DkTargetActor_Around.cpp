#include "GAS/DkTargetActor_Around.h"
#include "Abilities/GameplayAbility.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Net/UnrealNetwork.h"

ADkTargetActor_Around::ADkTargetActor_Around()
{
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	SetRootComponent(RootSceneComponent);

	DetectionSphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphereComponent"));
	DetectionSphereComponent->SetupAttachment(GetRootComponent());
	DetectionSphereComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	DetectionSphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECollisionResponse::ECR_Overlap);
	DetectionSphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ADkTargetActor_Around::OnNewActorInRange);

	bReplicates = true;
	ShouldProduceTargetDataOnServer = true;
}

void ADkTargetActor_Around::ConfigureDetection(float InDetectionRadius, const FGenericTeamId& InTeamId)
{
	DetectionRadius = InDetectionRadius;
	DetectionSphereComponent->SetSphereRadius(DetectionRadius);
	SetGenericTeamId(InTeamId);
}

void ADkTargetActor_Around::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkTargetActor_Around, TeamId);
	DOREPLIFETIME_CONDITION_NOTIFY(ADkTargetActor_Around, DetectionRadius, COND_None, REPNOTIFY_Always);
}

void ADkTargetActor_Around::OnRep_DetectionRadius()
{
	DetectionSphereComponent->SetSphereRadius(DetectionRadius);
}

void ADkTargetActor_Around::OnNewActorInRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex,
	bool                 bFromSweep,
	const FHitResult&    SweepResult)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	AActor* OwnerAvatarActor{ OwningAbility ? OwningAbility->GetAvatarActorFromActorInfo() : nullptr };
	if (OtherActor == OwnerAvatarActor)
	{
		return;
	}

	if (GetTeamAttitudeTowards(*OtherActor) != ETeamAttitude::Hostile)
	{
		return;
	}

	if (!HasAuthority())
	{
		return;
	}

	FGameplayAbilityTargetData_ActorArray* ActorArrayData{ new FGameplayAbilityTargetData_ActorArray() };
	ActorArrayData->SetActors(TArray<TWeakObjectPtr<AActor>>{ OtherActor });

	FGameplayAbilityTargetDataHandle TargetDataHandle;
	TargetDataHandle.Add(ActorArrayData);
	TargetDataReadyDelegate.Broadcast(TargetDataHandle);
}
