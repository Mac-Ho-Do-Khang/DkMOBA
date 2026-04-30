#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "DkGameplayAbility_Passive_Die.generated.h"

/**
 * 
 */
UCLASS()
class UDkGameplayAbility_Passive_Die : public UDkGameplayAbilityBase
{
	GENERATED_BODY()
	
public:

	UDkGameplayAbility_Passive_Die();

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

private:

	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float RewardRange{ 1000.f };

	TArray<AActor*> GetRewardTargets() const;

};
