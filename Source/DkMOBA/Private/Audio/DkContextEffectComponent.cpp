#include "Audio/DkContextEffectComponent.h"
#include "Audio/DkContextEffectsData.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

UDkContextEffectComponent::UDkContextEffectComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UDkContextEffectComponent::PlayContextEffect(
	USkeletalMeshComponent* MeshComponent,
	FName                   Socket,
	const FGameplayTag&     EffectTag,
	float                   VolumeMultiplier,
	float                   PitchMultiplier)
{
	// Sounds and particles are cosmetic; a dedicated server has no audio device and nothing to render, so skip.
	if (!ContextEffectsData || !MeshComponent || GetNetMode() == NM_DedicatedServer)
	{
		return;
	}

	const FVector EffectLocation{
		MeshComponent->DoesSocketExist(Socket) ? MeshComponent->GetSocketLocation(Socket) : MeshComponent->GetComponentLocation()
	};

	FGameplayTagContainer Contexts;
	if (bResolveSurfaceContext)
	{
		const FGameplayTag SurfaceContext{ ResolveSurfaceContext(EffectLocation) };
		if (SurfaceContext.IsValid())
		{
			Contexts.AddTag(SurfaceContext);
		}
	}

	TArray<USoundBase*> Sounds;
	TArray<UNiagaraSystem*> NiagaraSystems;
	ContextEffectsData->GetEffects(EffectTag, Contexts, Sounds, NiagaraSystems);

	if (Sounds.Num() > 0)
	{
		USoundBase* Sound{ Sounds[FMath::RandRange(0, Sounds.Num() - 1)] };
		UGameplayStatics::SpawnSoundAttached(
			Sound, MeshComponent, Socket,
			FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget,
			false, VolumeMultiplier, PitchMultiplier
		);
	}

	for (UNiagaraSystem* NiagaraSystem : NiagaraSystems)
	{
		UNiagaraFunctionLibrary::SpawnSystemAttached(
			NiagaraSystem, MeshComponent, Socket,
			FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true
		);
	}
}

FGameplayTag UDkContextEffectComponent::ResolveSurfaceContext(const FVector& Location) const
{
	UWorld* World{ GetWorld() };
	if (!World)
	{
		return FGameplayTag();
	}

	FCollisionQueryParams CollisionQueryParams;
	CollisionQueryParams.bReturnPhysicalMaterial = true;
	if (AActor* OwnerActor{ GetOwner() })
	{
		CollisionQueryParams.AddIgnoredActor(OwnerActor);
	}

	FHitResult HitResult;
	const FVector TraceEnd{ Location + FVector::DownVector * SurfaceTraceDistance };
	if (World->LineTraceSingleByChannel(HitResult, Location, TraceEnd, ECC_Visibility, CollisionQueryParams))
	{
		const EPhysicalSurface SurfaceType{ UPhysicalMaterial::DetermineSurfaceType(HitResult.PhysMaterial.Get()) };
		if (const FGameplayTag* FoundContext{ SurfaceTypeToContext.Find(SurfaceType) })
		{
			return *FoundContext;
		}
	}

	return FGameplayTag();
}
