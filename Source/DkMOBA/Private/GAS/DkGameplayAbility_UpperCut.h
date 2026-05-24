#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "DkGameplayAbility_UpperCut.generated.h"

class UAnimMontage;

/**
 * @brief Gameplay Ability implementing a chained upper-cut attack that launches hit targets into the air.
 *
 * Supports multiple combo stages with individual damage effects and push velocities.
 * Integrates with the combo system to allow seamless transitions between upper-cut sections.
 */
UCLASS()
class UDkGameplayAbility_UpperCut : public UDkBaseGameplayAbility
{
	GENERATED_BODY()
	
public:

	UDkGameplayAbility_UpperCut();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

	/** @brief Gets the gameplay tag associated with upper cut launch events. */
	static FGameplayTag GetUpperCutLaunchTag();

	/** @brief Gets the damage effect definition for the current combo state based on the current combo name. */
	const FDkGenericDamageEffectDef* GetDamageEffectDefForCurrentCombo() const;

private:

	/** @brief The damage gameplay effect class to apply to hit targets when the upper cut is launched. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	TSubclassOf<UGameplayEffect> UpperCutDamageEffect;

	/** @brief The animation montage to play when this ability is activated. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* UpperCutMontage;

	/** 
	 * @brief A mapping of upper cut combo section names to their corresponding damage effect definitions, 
	 * which include the damage gameplay effect class and push velocity.
	 * 
	 * This is used to determine which damage effect to apply and how much to push hit targets based on the current combo state.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	TMap<FName, FDkGenericDamageEffectDef> UpperCutComboDamageMap;

	/** @brief Called when the upper cut launch event is received. */
	UFUNCTION()
	void LaunchUpperCut(FGameplayEventData EventData);

	/** @brief Callback function that is called when an upper cut combo change event is received. */
	UFUNCTION()
	void OnUpperCutComboChangedEventReceived(FGameplayEventData EventData);

	/** @brief Callback function that is called when the input to continue the combo is pressed. */
	UFUNCTION()
	void OnBasicAttackInputPressedEventReceived(FGameplayEventData EventData);

	/** 
	 * @brief Callback function that is called when combo target location events are received to apply damage and launch hit targets.
	 * 
	 * Actual damage application is handled here.
	 * 
	 * Target locations are sockets of owner character's skeletal mesh taht are sent during the attack montage.
	 * Their locations are then used to perform sphere traces to detect hit targets.
	 */
	UFUNCTION()
	void OnComboTargetLocationsEventReceived(FGameplayEventData EventData);

	/** @brief Cached name of the next attack combo to play. */
	FName NextUpperCutComboName;

	/** @brief The radius of the sphere trace used to detect hit targets for the combo attacks. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float SphereTraceRadius{ 120.f };

	/** @brief The upward launch speed to apply to hit targets of the upper cut. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float UpperCutTargetLaunchSpeed{ 800.f };

	/** @brief The upward launch speed to apply to self when performing the upper cut. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float UpperCutSelfLaunchSpeed{ 600.f };

	/** 
	 * @brief The upward launch speed to self and enemies when performing consecutive upper cuts in the combo. 
	 * 
	 * This is used to create a sense of increasing momentum as the player successfully continues the upper cut combo. 
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float UpperCutComboHoldSpeed{ 200.f };

};
