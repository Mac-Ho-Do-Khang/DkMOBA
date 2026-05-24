#pragma once

#include "CoreMinimal.h"
#include "GAS/DkPassiveGameplayAbility.h"
#include "DkGameplayAbility_Passive_Launch.generated.h"

/**
 * @brief Passive Gameplay Ability that applies a launch impulse to the owning character when activated.
 *
 * Intended to be triggered via a gameplay tag event from other abilities such as the
 * upper-cut, providing airborne follow-up movement.
 */
UCLASS()
class UDkGameplayAbility_Passive_Launch : public UDkPassiveGameplayAbility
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
