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
	
private:

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> ComboMontage;

};
