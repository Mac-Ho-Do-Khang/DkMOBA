#include "GAS/DkProjectileActor.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "GameplayCueManager.h"
#include "Net/UnrealNetwork.h"

ADkProjectileActor::ADkProjectileActor()
{
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	RootComponent = RootSceneComponent;

	bReplicates = true;
}

void ADkProjectileActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADkProjectileActor::LaunchProjectile(
	float                     InSpeed, 
	float                     InMaxRange, 
	AActor*                   InTargetActor, 
	FGenericTeamId            InOwnerTeamId, 
	FGameplayEffectSpecHandle InHitEffectSpecHandle)
{
	ProjectileSpeed = InSpeed;
	TargetActor = InTargetActor;
	SetGenericTeamId(InOwnerTeamId);
	HitEffectSpecHandle = InHitEffectSpecHandle;

	FRotator OwnerViewRotation{ GetActorRotation() };
	if (GetOwner())
	{
		FVector OwnerViewLocation;
		GetOwner()->GetActorEyesViewPoint(OwnerViewLocation, OwnerViewRotation);
	}
	MovementDirection = OwnerViewRotation.Vector();

	float TravelMaxTime{ InMaxRange / InSpeed };
	GetWorldTimerManager().SetTimer(MaxRangeTimerHandle, this, &ADkProjectileActor::OnMaxRangeReached, TravelMaxTime);
}

void ADkProjectileActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkProjectileActor, OwnerTeamId);
	DOREPLIFETIME(ADkProjectileActor, MovementDirection);
	DOREPLIFETIME(ADkProjectileActor, ProjectileSpeed);
	DOREPLIFETIME(ADkProjectileActor, TargetActor);
}

FGenericTeamId ADkProjectileActor::GetGenericTeamId() const
{
	return OwnerTeamId;
}

void ADkProjectileActor::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	OwnerTeamId = NewTeamID;
}

void ADkProjectileActor::NotifyActorBeginOverlap(AActor* OtherActor)
{
	if (!OtherActor || OtherActor == GetOwner())
	{
		return;
	}

	if (GetTeamAttitudeTowards(*OtherActor) != ETeamAttitude::Hostile)
	{
		return;
	}

	UAbilitySystemComponent* OtherASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor)};
	if (IsValid(OtherASC))
	{
		if (HitEffectSpecHandle.IsValid() && HasAuthority())
		{
			// Apply the hit effect to the other actor using the hit result stored in the effect context of the hit effect spec handle
			OtherASC->ApplyGameplayEffectSpecToSelf(*HitEffectSpecHandle.Data.Get());

			// Clear the max range timer to prevent the projectile from being destroyed twice if it hits an actor before reaching its max range
			GetWorldTimerManager().ClearTimer(MaxRangeTimerHandle);
		}

		FHitResult HitResult;
		HitResult.ImpactPoint = GetActorLocation();
		HitResult.ImpactNormal = GetActorForwardVector();
		SendLocalHitGameplayCue(OtherActor, HitResult);

		Destroy();
	}
}

void ADkProjectileActor::OnMaxRangeReached()
{
	Destroy();
}

void ADkProjectileActor::SendLocalHitGameplayCue(AActor* CueTargetActor, const FHitResult& HitResult)
{
	FGameplayCueParameters CueParameters;
	CueParameters.Location = HitResult.ImpactPoint;
	CueParameters.Normal = HitResult.ImpactNormal;

	UAbilitySystemGlobals::Get().GetGameplayCueManager()->HandleGameplayCue(
		CueTargetActor, HitGameplayCueTag, EGameplayCueEvent::Executed, CueParameters
	);
}

void ADkProjectileActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority())
	{
		if (TargetActor)
		{
			MovementDirection = (TargetActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		}
	}

	SetActorLocation(GetActorLocation() + MovementDirection * ProjectileSpeed * DeltaTime);
}

