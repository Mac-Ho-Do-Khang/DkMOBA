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
	DetectionSphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ADkTargetActor_BlackHole::OnActorInRange);
	DetectionSphereComponent->OnComponentEndOverlap.AddDynamic(this, &ADkTargetActor_BlackHole::OnActorOutOfRange);

	VisualEffectComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("VisualEffectComponent"));
	VisualEffectComponent->SetupAttachment(GetRootComponent());

	bReplicates = true;
	ShouldProduceTargetDataOnServer = true;
	PrimaryActorTick.bCanEverTick = true;
}

void ADkTargetActor_BlackHole::ConfigureBlackHole(float InRange, float InPullSpeed, float InDuration, const FGenericTeamId& InTeamId)
{
	BlackHoleRange = InRange;
	DetectionSphereComponent->SetSphereRadius(BlackHoleRange);
	BlackHolePullSpeed = InPullSpeed;
	BlackHoleDuration = InDuration;
	SetGenericTeamId(InTeamId);
}

void ADkTargetActor_BlackHole::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkTargetActor_BlackHole, TeamId);
	DOREPLIFETIME_CONDITION_NOTIFY(ADkTargetActor_BlackHole, BlackHoleRange, COND_None, REPNOTIFY_Always);
}

void ADkTargetActor_BlackHole::OnActorInRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex,
	bool                 bFromSweep,
	const FHitResult&    SweepResult)
{
}

void ADkTargetActor_BlackHole::OnActorOutOfRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex)
{
}

void ADkTargetActor_BlackHole::OnRep_BlackHoleRange()
{
	DetectionSphereComponent->SetSphereRadius(BlackHoleRange);
}
