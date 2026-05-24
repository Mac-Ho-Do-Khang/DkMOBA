#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "GameplayEffectTypes.h"

#include "DkGameplayAbility_Laser.generated.h"

class ADkTargetActor_Line;
class UAnimMontage;

/**
 * @brief Gameplay Ability that fires a continuous laser beam consuming mana each tick.
 *
 * Uses `ADkTargetActor_Line` for real-time target acquisition and terminates
 * automatically when the owner's mana is fully depleted.
 */
UCLASS()
class UDkGameplayAbility_Laser : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Overrides the base implementation to define the logic for when the ability ends. */
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool                                 bReplicateEndAbility,
		bool                                 bWasCancelled) override;

	/** @brief Returns the gameplay tag used to trigger the laser shoot event from the animation notify. */
	static FGameplayTag GetLaserShootEventTag();

private:

	/** @brief Animation montage played when shooting the laser. */
	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	UAnimMontage* LaserMontage;

	/** @brief Gameplay effect class applied to the owner when shooting the laser, used to consume mana. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> ConsumptionEffectClass;

	/** @brief Gameplay effect class applied to targets hit by the laser, used to apply damage and other effects. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> HitEffectClass;

	/** @brief The speed at which targets hit by the laser will be pushed away from the owner. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float HitEffectPushSpeed{ 3000.f };

	/**
	 * @brief Cached handle for the gameplay effect applied to the owner when shooting the laser, 
	 * used to remove the effect when the ability ends. 
	 */
	FActiveGameplayEffectHandle ConsumptionEffectHandle;

	/** @brief Callback function for when the animation notify event for shooting the laser is received. */
	UFUNCTION()
	void OnLaserShootEventReceived(FGameplayEventData Payload);

	/** @brief Callback function for when the mana attribute changes, used to end the ability if the mana is depleted. */
	void OnManaChanged(const FOnAttributeChangeData& Data);

	/** 
	 * @brief Callback function for when the target data is received from the targeting task, 
	 * used to apply damage and effects to the targets. 
	 */
	UFUNCTION()
	void OnTargetReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

// ----------------------------------------------------------------------------
//								Line Target Actor
// ----------------------------------------------------------------------------

public:

private:

	/** @brief The maximum range for the line trace to detect targets. */
	UPROPERTY(EditDefaultsOnly, Category = "Target")
	float LineTargetActorRange{ 4000.f };

	/** @brief The radius of the sphere used for collision detection along the line trace. */
	UPROPERTY(EditDefaultsOnly, Category = "Target")
	float LineTargetActorRadius{ 30.f };

	/** @brief The interval in seconds at which the line trace should be performed to detect targets. */
	UPROPERTY(EditDefaultsOnly, Category = "Target")
	float LineTargetActorTargetingInterval{ 0.1f };

	/** @brief Target actor class used to perform the line trace for the laser. */
	UPROPERTY(EditDefaultsOnly, Category = "Target")
	TSubclassOf<ADkTargetActor_Line> LineTargetActorClass;

	/** @brief Name of the socket on the owner actor for the line target actor to attach to. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Target")
	FName LineTargetActorAttachmentSocketName{ "LaserSocket" };

};
