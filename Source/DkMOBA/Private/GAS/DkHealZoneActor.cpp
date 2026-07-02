#include "GAS/DkHealZoneActor.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Particles/ParticleSystemComponent.h"
#include "Net/UnrealNetwork.h"

ADkHealZoneActor::ADkHealZoneActor()
{
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	SetRootComponent(RootSceneComponent);

	DetectionSphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphereComponent"));
	DetectionSphereComponent->SetupAttachment(GetRootComponent());
	DetectionSphereComponent->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	DetectionSphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECollisionResponse::ECR_Overlap);
	DetectionSphereComponent->OnComponentBeginOverlap.AddDynamic(this, &ADkHealZoneActor::OnNewActorInRange);
	DetectionSphereComponent->OnComponentEndOverlap.AddDynamic(this, &ADkHealZoneActor::OnActorOutOfRange);

	VisualEffectComponent = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("VisualEffectComponent"));
	VisualEffectComponent->SetupAttachment(GetRootComponent());

	bReplicates = true;
}

void ADkHealZoneActor::ConfigureHealZone(float InRadius, const FGenericTeamId& InTeamId)
{
	HealZoneRadius = InRadius;
	DetectionSphereComponent->SetSphereRadius(HealZoneRadius);
	SetGenericTeamId(InTeamId);
}

void ADkHealZoneActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkHealZoneActor, TeamId);
	DOREPLIFETIME_CONDITION_NOTIFY(ADkHealZoneActor, HealZoneRadius, COND_None, REPNOTIFY_Always);
}

void ADkHealZoneActor::OnRep_HealZoneRadius()
{
	DetectionSphereComponent->SetSphereRadius(HealZoneRadius);
}

void ADkHealZoneActor::OnNewActorInRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex,
	bool                 bFromSweep,
	const FHitResult&    SweepResult)
{
	if (!OtherActor || GetTeamAttitudeTowards(*OtherActor) != ETeamAttitude::Friendly)
	{
		return;
	}

	ActorsInZone.Add(OtherActor);
}

void ADkHealZoneActor::OnActorOutOfRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex)
{
	if (OtherActor)
	{
		ActorsInZone.Remove(OtherActor);
	}
}
