#pragma once

#include "CoreMinimal.h"
#include "GAS/DkPassiveGameplayAbility.h"
#include "DkGameplayAbility_Launched.generated.h"

/**
 * @brief Passive Gameplay Ability that applies a launch impulse to the owning character when activated.
 *
 * Intended to be triggered via a gameplay tag event from other abilities such as the
 * upper-cut, providing airborne follow-up movement.
 */
UCLASS()
class UDkGameplayAbility_Launched : public UDkPassiveGameplayAbility
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_Launched();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

	/** @brief Returns the gameplay tag used to trigger this passive launch ability via a gameplay event. */
	static FGameplayTag GetPassiveLaunchActivationTag();

private:
	
};
