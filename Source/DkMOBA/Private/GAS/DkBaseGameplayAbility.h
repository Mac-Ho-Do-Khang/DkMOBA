#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GenericTeamAgentInterface.h"

#include "DkBaseGameplayAbility.generated.h"

class UAnimInstance;

/**
 * @brief Base Gameplay Ability class providing shared utility functions for all abilities in the project.
 *
 * Enforces the ability-level gating mechanic (level 0 = locked), and exposes helpers
 * for socket-based sphere-trace attack detection, push effects, anim instance access, etc.
 * 
 * To be subclassed for specific ability implementations.
 */
UCLASS()
class UDkBaseGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:

	UDkBaseGameplayAbility();

	/** 
	 * @brief Allows the ability to be activated only if its level is greater than 0.
	 * 
	 * This allows the ability learning mechanic to be implemented by simply granting the active ability with a level 
	 * of 0 and then increasing its level when the player learns it.
	 * 
	 * Passive abilities (e.g., basic movement, die) are granted with default level of 0
	 */
	virtual bool CanActivateAbility(
		const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayTagContainer*	 SourceTags = nullptr, 
		const FGameplayTagContainer*	 TargetTags = nullptr, 
		OUT   FGameplayTagContainer*	 OptionalRelevantTags = nullptr) const override;
	
protected:

	/** 
	 * @brief Helper function to get the owning actor's anim instance. 
	 * 
	 * @return `nullptr` if the owning actor does not have a skeletal mesh component or anim instance. 
	 */
	UAnimInstance* GetOwnerAnimInstance() const;

	/**
	 * @brief Helper function to perform a sphere trace for each pair of consecutive target locations 
	 * in the given target data handle and return the hit results.
	 *
	 * @param TargetDataHandle  The target data handle containing the target locations.
	 * @param SweepRadius		The radius of the sphere trace.
	 * @param bDebugDraw		Whether to draw debug visuals for the trace.
	 * @param bIgnoreSelf		Whether to ignore the owning actor in the trace.
	 * @return	An array of hit results from the sphere traces.
	 */
	TArray<FHitResult> GetHitResultsFromAttackTargetLocationsData(
		const FGameplayAbilityTargetDataHandle& TargetDataHandle,
		float									SweepRadius = 30.f,
		ETeamAttitude::Type						AttitudeToCheck = ETeamAttitude::Hostile,
		bool									bDebugDraw = false,
		bool									bIgnoreSelf = true) const;

	/** @brief Whether debug visuals for traces should be drawn. */
	UFUNCTION()
	FORCEINLINE bool GetShouldDrawDebugTraces() const { return bShouldDrawDebugTraces; }

	/** @brief Applies a push to the owning actor in the given direction and strength. */
	void PushSelf(const FVector& PushVelocity);

	/** @brief Applies a push to the given target actor in the given direction and strength. */
	void PushTarget(AActor* TargetActor, const FVector& PushVelocity);

	/** @brief Applies a push to each of the given target actors in the given direction and strength. */
	void PushTargets(const TArray<AActor*>& TargetActors, const FVector& PushVelocity);

	/** @brief Applies a push to each of the targets specified in the given target data handle in the given direction and strength. */
	void PushTargets(const FGameplayAbilityTargetDataHandle& TargetDataHandle, const FVector& PushVelocity);

	/** @brief Applies a push to each of the given target actors, originating from the given location and in the given direction and strength. */
	void PushTargetsFromLocation(const TArray<AActor*>& TargetActors, const FVector& PushOrigin, float PushSpeed);

	/** @brief Applies a push to each of the targets specified in the given target data handle, originating from the given location and in the given direction and strength. */
	void PushTargetsFromLocation(const FGameplayAbilityTargetDataHandle& TargetDataHandle, const FVector& PushOrigin, float PushSpeed);

	/** @brief Applies a push to each of the targets specified in the given target data handle, originating from the owning actor's current location. */
	void PushTargetsFromOwnerLocation(const FGameplayAbilityTargetDataHandle& TargetDataHandle, float PushSpeed);

	/** @brief Caches a pointer to the avatar character for quick access in ability logic. */
	ACharacter* GetCachedAvatarCharacter();

	/** @brief Applies a gameplay effect to the target specified in the given hit result. */
	void ApplyGameplayEffectToTargetWithHitResult(
		const FHitResult&			 HitResult,
		TSubclassOf<UGameplayEffect> GameplayEffectClass,
		int32						 GameplayEffectLevel = 1);

	/**
	 * @brief Applies effects to the given actors split by their attitude toward the owner: the hostile
	 * effect to hostile actors and the friendly effect to friendly ones.
	 *
	 * Either effect class may be left unset to skip affecting that side, letting the same call damage
	 * enemies, buff allies, or both. Intended to be called on the authority.
	 */
	void ApplyEffectsSplitByTeam(
		const TArray<AActor*>&       TargetActors,
		TSubclassOf<UGameplayEffect> HostileEffectClass,
		TSubclassOf<UGameplayEffect> FriendlyEffectClass);

	/** @brief Gets the actor that the owning actor is currently aiming at within the given distance and attitude. */
	AActor* GetAimTargetActor(float AimDistance, ETeamAttitude::Type AttitudeToCheck = ETeamAttitude::Hostile) const;

	/** @brief Plays the given montage on the owning actor's anim instance. */
	void PlayMontageLocally(UAnimMontage* MontageToPlay);

	/** @brief Stops the given montage after it finishes playing the current section, ensuring complete animation. */
	void StopMontageAfterCurrentSection(UAnimMontage* MontageToStop);

	/** @brief Retrieves the team ID of the owning actor for team-based interactions. */
	FGenericTeamId GetAbilityOwnerTeamId() const;

	/** @brief Checks if the given actor has the specified attitude towards the owning actor's team. */
	bool IsActorTeamAttitude(AActor* OtherActor, ETeamAttitude::Type AttitudeToCheck) const;

	/** @brief Sends a gameplay event with the specified tag and payload to the owning actor. */
	void SendLocalGameplayEvent(const FGameplayTag& EventTag, const FGameplayEventData& Payload) const;

private:

	/** 
	 * @brief Whether to draw debug visuals for the traces.
	 * 
	 * The traces can be performed within either:
	 * - the ability itself, or 
	 * - separate target actors used for targeting (e.g. ground pick target actor).
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Debug")
	bool bShouldDrawDebugTraces{ false };

	/** @brief Cached pointer to the avatar character for quick access in ability logic. */
	UPROPERTY()
	ACharacter* CachedAvatarCharacter;

};
