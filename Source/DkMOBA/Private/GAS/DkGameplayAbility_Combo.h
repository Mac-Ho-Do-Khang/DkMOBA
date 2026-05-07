#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "DkGameplayAbility_Combo.generated.h"

/**
 * @brief Gameplay Ability implementing a chained melee combo attack system.
 *
 * Waits for repeated basic-attack input presses to advance through montage sections,
 * applies a per-stage damage effect, and detects hit targets via socket-based sphere
 * traces sent from animation notifies.
 */
UCLASS()
class UDkGameplayAbility_Combo : public UDkGameplayAbilityBase
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_Combo();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle, 
		const FGameplayAbilityActorInfo*	 ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, 
		const FGameplayEventData*			 TriggerEventData) override;

	/** @brief Gets the parent gameplay tag associated with combo change events. */
	static FGameplayTag GetComboChangedEventTag();

	/** @brief Gets the specific gameplay tag associated with combo end events. */
	static FGameplayTag GetComboEndedEventTag();

	/** @brief Gets the parent gameplay tag associated with combo target location events. */
	static FGameplayTag GetComboTargetLocationEventTag();
	
private:

	/** @brief Helper function to set up a task that waits for the player to press the input to continue the combo. */
	void SetUpWaitInputPressTask();

	/** @brief Helper function that attempts to commit the next combo attack based on the current combo state. */
	void TryCommitCombo();

	/** @brief The animation montage that contains the combo attack animations. To be set in the editor. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* ComboMontage;

	/** 
	 * @brief A mapping of attack combo section names to their corresponding damage gameplay effect classes.
	 * 
	 * This is used to determine which damage effect to apply based on the current combo state.
	 * 
	 * @warning The tag is expected to be in the format "Ability.BasicAttack.Combo.Change.[ComboName]"
	 * and the keys are expected to be named "[ComboName]" for this to work correctly.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	TMap<FName, TSubclassOf<UGameplayEffect>> AttackComboNameDamageEffectMap;

	/** @brief Gets the appropriate damage gameplay effect class based on the current combo state. */
	TSubclassOf<UGameplayEffect> GetDamageEffectForCurrentCombo() const;

	/** @brief A default damage gameplay effect class to use if no specific effect is found for the current combo state. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	TSubclassOf<UGameplayEffect> DefaultDamageEffect;

	/** @brief Callback function that is called when a combo change event is received. */
	UFUNCTION()
	void OnComboChangedEventReceived(FGameplayEventData EventData);

	/**
	 * @brief Callback function that is called when combo target location events are received to apply damage.
	 * 
	 * Actual damage application is handled here.
	 *
	 * Target locations are sockets of owner character's skeletal mesh taht are sent during the attack montage.
	 * Their locations are then used to perform sphere traces to detect hit targets.
	 */
	UFUNCTION()
	void OnComboTargetLocationsEventReceived(FGameplayEventData EventData);

	/** @brief Cached name of the next attack combo to play. */
	FName NextBasicAttackComboName;

	/** @brief Callback function that is called when the player presses the input to continue the combo. */
	UFUNCTION()
	void OnInputPressed(float TimeWaited);

};
