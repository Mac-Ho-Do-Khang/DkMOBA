#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "PhysicalMaterials/PhysicalMaterial.h"

#include "DkContextEffectComponent.generated.h"

class UDkContextEffectsData;
class USkeletalMeshComponent;

/**
 * @brief Plays surface-aware motion sounds and particles (footsteps, landings, etc.) for the owning character.
 *
 * Driven by the "Play Context Effect" anim notify: given an effect tag and socket, it optionally resolves the
 * surface underfoot into a context tag, looks the effect up in the character's assigned data asset, and spawns
 * the resulting sound and particles attached to the socket.
 *
 * Playback is purely local and cosmetic. Because each machine runs its own copy of the animation, the notify
 * fires (and this plays) on every client independently, so no replication is required; it is skipped entirely
 * on a dedicated server.
 */
UCLASS(ClassGroup = (DkMOBA), meta = (BlueprintSpawnableComponent))
class UDkContextEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	UDkContextEffectComponent();

	/** @brief Plays the sound/particles configured for the given effect tag at the given socket. */
	void PlayContextEffect(
		USkeletalMeshComponent* MeshComponent,
		FName                   Socket,
		const FGameplayTag&     EffectTag,
		float                   VolumeMultiplier,
		float                   PitchMultiplier);

private:

	/** @brief This character's library of effect tags to sounds/particles. */
	UPROPERTY(EditAnywhere, Category = "Context Effects")
	TObjectPtr<UDkContextEffectsData> ContextEffectsData;

	/** @brief Whether to trace the surface underfoot and turn it into a context tag before looking up the effect. */
	UPROPERTY(EditAnywhere, Category = "Context Effects")
	bool bResolveSurfaceContext{ true };

	/** @brief How far down to trace from the effect socket when resolving the surface. */
	UPROPERTY(EditAnywhere, Category = "Context Effects")
	float SurfaceTraceDistance{ 200.f };

	/** @brief Maps a physical surface type to the context tag used when looking up effects (e.g. Concrete, Grass). */
	UPROPERTY(EditAnywhere, Category = "Context Effects")
	TMap<TEnumAsByte<EPhysicalSurface>, FGameplayTag> SurfaceTypeToContext;

	/** @brief Traces down from the given location and returns the mapped context tag for the surface hit, if any. */
	FGameplayTag ResolveSurfaceContext(const FVector& Location) const;
};
