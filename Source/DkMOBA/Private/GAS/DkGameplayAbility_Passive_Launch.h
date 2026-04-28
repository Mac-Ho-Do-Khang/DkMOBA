#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "DkGameplayAbility_Passive_Launch.generated.h"

/**
 * 
 */
UCLASS()
class UDkGameplayAbility_Passive_Launch : public UDkGameplayAbilityBase
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_Passive_Launch();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

	static FGameplayTag GetPassiveLaunchActivationTag();

private:
	
};
