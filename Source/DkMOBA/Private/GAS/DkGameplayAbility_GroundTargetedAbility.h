#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"

#include "DkGameplayAbility_GroundTargetedAbility.generated.h"

class ADkTargetActor_GroundPick;
class UAbilityTask_PlayMontageAndWait;
class UAnimMontage;
class UGameplayEffect;

/**
 * @brief Abstract base for gameplay abilities that begin with a ground-pick targeting phase.
 *
 * Shared by abilities that aim a target actor at a point on the ground, then react to the
 * player confirming or cancelling that placement. Also provides the shared "Aiming"/"Focusing"
 * gameplay effects applied while targeting/holding, used by abilities that enter a hold phase
 * after the target is confirmed.
 */
UCLASS()
class UDkGameplayAbility_GroundTargetedAbility : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_GroundTargetedAbility();

	/** @brief Overrides the base implementation to remove any active Aiming/Focusing effects when the ability ends. */
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool                                 bReplicateEndAbility,
		bool                                 bWasCancelled) override;

protected:

	/**
	 * @brief Plays an optional target montage and spawns a ground-pick target actor configured with the
	 * given radius/distance, wiring its confirm/cancel outcomes to the corresponding virtual hooks below.
	 *
	 * To be called by subclasses when activating the ability, to begin their ground-targeting phase.
	 */
	void StartGroundPickTargeting(
		TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass,
		float                                  TraceRadius,
		float                                  TraceDistance,
		UAnimMontage*                          TargetMontage);

	/** @brief Hook for subclasses to further configure the spawned ground-pick target actor (e.g. friendly-only targeting). Default does nothing. */
	virtual void ConfigureGroundPickTargetActor(ADkTargetActor_GroundPick* SpawnedTargetActor) {}

	/**
	 * @brief Called once the player confirms a ground target location and the ability has been successfully committed.
	 *
	 * Must be implemented by subclasses to define what happens once a target location is picked.
	 */
	virtual void OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle) PURE_VIRTUAL(UDkGameplayAbility_GroundTargetedAbility::OnGroundTargetPicked, );

	/** @brief Called if the player cancels ground targeting before confirming. Default implementation simply ends the ability. */
	virtual void OnGroundTargetPickCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

	/** @brief Detaches the "end ability" delegates from the target montage task, used by subclasses that continue into a hold phase after the target montage ends. */
	void UnbindGroundTargetMontageEndDelegates();

// ----------------------------------------------------------------------------
//								Aiming Effect
// ----------------------------------------------------------------------------

	/** @brief The gameplay effect class to apply to the player while aiming. */
	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	TSubclassOf<UGameplayEffect> AimingGameplayEffectClass;

	/** @brief Applies the aiming gameplay effect to the player. */
	void AddAimingEffect();

	/** @brief Removes the aiming gameplay effect from the player. */
	void RemoveAimingEffect();

// ----------------------------------------------------------------------------
//								Focusing Effect
// ----------------------------------------------------------------------------

	/** @brief The gameplay effect class to apply to the player while holding/channeling after the target is confirmed. */
	UPROPERTY(EditDefaultsOnly, Category = "Focusing")
	TSubclassOf<UGameplayEffect> FocusingGameplayEffectClass;

	/** @brief Applies the focusing gameplay effect to the player. */
	void AddFocusingEffect();

	/** @brief Removes the focusing gameplay effect from the player. */
	void RemoveFocusingEffect();

private:

	/** @brief Handle to the currently active ground target montage task, used to detach delegates when transitioning into a hold phase. */
	UPROPERTY()
	UAbilityTask_PlayMontageAndWait* GroundTargetMontageTask;

	/** @brief Handle to the currently applied aiming gameplay effect, used for removal when ability is activated or cancelled. */
	FActiveGameplayEffectHandle AimingGameplayEffectHandle;

	/** @brief Handle to the currently applied focusing gameplay effect, used for removal when ability is activated or cancelled. */
	FActiveGameplayEffectHandle FocusingGameplayEffectHandle;

	/** @brief Callback for when the ground pick target data is confirmed by the player. Commits the ability and forwards to the corresponding virtual hook. */
	UFUNCTION()
	void HandleGroundTargetDataValid(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

	/** @brief Callback for when the ground pick target data is cancelled by the player. Forwards to the corresponding virtual hook. */
	UFUNCTION()
	void HandleGroundTargetDataCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

};
