#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkGameplayAbility_Blackhole.generated.h"

class ADkTargetActor_BlackHole;
class ADkTargetActor_GroundPick;
class UAbilityTask_PlayMontageAndWait;
class UAbilityTask_WaitTargetData;
class UAnimMontage;

/**
 * @brief Gameplay Ability that lets the player aim and trigger a black hole effect.
 *
 * Uses `ADkTargetActor_GroundPick` for interactive ground targeting, then plays a
 * cast montage and applies radial damage to all targets within the black hole area.
 */
UCLASS()
class UDkGameplayAbility_Blackhole : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_Blackhole();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Overrides the base implementation to clean up the black hole target actor and effects when the ability ends. */
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool                                 bReplicateEndAbility,
		bool                                 bWasCancelled) override;

private:

	/** @brief The animation montage to play when the ability is activated. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* BlackHoleTargetMontage;

	/** @brief The animation montage to play when the ability is held. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* BlackHoleHoldMontage;
	
	/** @brief The animation montage to play when the black hole explodes. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* BlackHoleExplodeMontage;

	/** @brief The target actor class used for ground picking. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass;

	/** @brief The target actor class used for the black hole effect. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	TSubclassOf<ADkTargetActor_BlackHole> BlackHoleTargetClass;

	/** @brief The radius of the black hole area around the targeted point. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float BlackHoleAreaRadius{ 500.f };

	/** @brief The maximum distance forward from the camera that the black hole can be targeted. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float BlackHoleDistance{ 2000.f };

	/** @brief The speed at which actors are pulled towards the center of the black hole. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float BlackHolePullSpeed{ 500.f };
	
	/** @brief The speed at which actors are pushed away from the center of the black hole when it explodes. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float BlackHolePushSpeed{ 500.f };

	/** @brief The duration for which the black hole will remain active. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float BlackHoleDuration{ 3.f };

	/** @brief The gameplay effect class to apply to targets affected by the black hole. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> BlackHoleDamageEffectClass;

	/** @brief Gameplay cue tag to trigger when the black hole explodes. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	FGameplayTag BlackHoleExplosionGameplayCueTag;

	/** @brief Handle to the currently active montage task, used for redo when ability is cancelled during targeting. */
	UPROPERTY()
	UAbilityTask_PlayMontageAndWait* BlackHoleTargetMontageTask;

	/** @brief Handle to the currently active wait-target-data task, used for cancellation when the ability ends. */
	UPROPERTY()
	UAbilityTask_WaitTargetData* BlackHoleWaitTargetDataTask;

	/** @brief Callback for when the target data is received from the ground pick task. Place the actual black hole. */
	UFUNCTION()
	void OnAbilityPlacementReceived(const FGameplayAbilityTargetDataHandle& TargetData);

	/** @brief Callback for when the target data task is cancelled (e.g. player cancels targeting). */
	UFUNCTION()
	void OnAbilityPlacementCancelled(const FGameplayAbilityTargetDataHandle& TargetData);

	/** @brief Callback for when the target data is received from the black hole target actor. Apply damage and effects to targets. */
	UFUNCTION()
	void OnBlackHoleTargetsReceived(const FGameplayAbilityTargetDataHandle& TargetData);

// ----------------------------------------------------------------------------
//								Aiming Effect
// ----------------------------------------------------------------------------

private:

	/** @brief The gameplay effect class to apply to the player while aiming. */
	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	TSubclassOf<UGameplayEffect> AimingGameplayEffectClass;

	/** @brief Handle to the currently applied aiming gameplay effect, used for removal when ability is activated or cancelled. */
	FActiveGameplayEffectHandle AimingGameplayEffectHandle;

	/** @brief Applies the aiming gameplay effect to the player. */
	void AddAimingEffect();

	/** @brief Removes the aiming gameplay effect from the player. */
	void RemoveAimingEffect();

// ----------------------------------------------------------------------------
//								Focusing Effect
// ----------------------------------------------------------------------------

private:

	/** @brief The gameplay effect class to apply to the player while focusing the black hole. */
	UPROPERTY(EditDefaultsOnly, Category = "Focusing")
	TSubclassOf<UGameplayEffect> FocusingGameplayEffectClass;

	/** @brief Handle to the currently applied focusing gameplay effect, used for removal when ability is activated or cancelled. */
	FActiveGameplayEffectHandle FocusingGameplayEffectHandle;

	/** @brief Applies the focusing gameplay effect to the player. */
	void AddFocusingEffect();

	/** @brief Removes the focusing gameplay effect from the player. */
	void RemoveFocusingEffect();

};
