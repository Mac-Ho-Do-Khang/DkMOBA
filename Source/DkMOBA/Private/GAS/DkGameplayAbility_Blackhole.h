#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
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
class UDkGameplayAbility_Blackhole : public UDkGameplayAbilityBase
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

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

	/** @brief The target actor class used for ground picking. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass;

	/** @brief The target actor class used for the black hole effect. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	TSubclassOf<ADkTargetActor_BlackHole> BlackHoleTargetClass;

	/** @brief The radius of the black hole area around the targeted point. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float BlackHoleAreaRadius{ 300.f };

	/** @brief The speed at which actors are pulled towards the center of the black hole. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float BlackHolePullSpeed{ 1000.f };

	/** @brief The duration for which the black hole will remain active. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float BlackHoleDuration{ 5.f };

	/** @brief The maximum distance forward from the camera that the black hole can be targeted. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float BlackHoleDistance{ 2000.f };

	/** @brief Handle to the currently active montage task, used for redo when ability is cancelled during targeting. */
	UPROPERTY()
	UAbilityTask_PlayMontageAndWait* BlackHoleTargetMontageTask;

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

	UPROPERTY(EditDefaultsOnly, Category = "Aiming")
	TSubclassOf<UGameplayEffect> AimingGameplayEffectClass;

	FActiveGameplayEffectHandle AimingGameplayEffectHandle;

	void AddAimingEffect();

	void RemoveAimingEffect();

};
