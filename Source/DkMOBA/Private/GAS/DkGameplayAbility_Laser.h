#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "GameplayEffectTypes.h"

#include "DkGameplayAbility_Laser.generated.h"

class UAnimMontage;

/**
 * 
 */
UCLASS()
class UDkGameplayAbility_Laser : public UDkGameplayAbilityBase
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

};
