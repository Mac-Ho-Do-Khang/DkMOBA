#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "DkGameplayAbility_Combo.generated.h"

/**
 * 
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
	
private:

	/** @brief Helper function to set up a task that waits for the player to press the input to continue the combo. */
	void SetUpWaitInputPressTask();

	/** 
	 * @brief Helper function that attempts to commit the next combo attack if the player has pressed 
	 * the input within the allowed time window. 
	 */
	void TryCommitCombo();

	/** @brief The animation montage that contains the combo attack animations. To be set in the editor. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> ComboMontage;

	/** @brief Callback function that is called when a combo change event is received. */
	UFUNCTION()
	void OnComboChangedEventReceived(FGameplayEventData EventData);

	/** @brief Callback function that is called when the player presses the input to continue the combo. */
	UFUNCTION()
	void OnInputPressed(float TimeWaited);

	/** @brief Cached name of the next attack combo to play. */
	FName NextAttackComboName;

};
