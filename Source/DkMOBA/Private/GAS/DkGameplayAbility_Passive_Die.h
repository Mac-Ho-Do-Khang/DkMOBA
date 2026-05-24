#pragma once

#include "CoreMinimal.h"
#include "GAS/DkPassiveGameplayAbility.h"
#include "DkGameplayAbility_Passive_Die.generated.h"

/**
 * @brief Passive Gameplay Ability triggered when the owning character's health reaches zero.
 *
 * Handles death logic and distributes experience and gold rewards to the killer and
 * nearby allies based on the victim's level and configurable reward multipliers.
 */
UCLASS()
class UDkGameplayAbility_Passive_Die : public UDkPassiveGameplayAbility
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

	/** @brief The range within which the killer and allies can receive rewards for killing this character. */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float RewardRange{ 1000.f };

	/** @brief The base amount of experience to reward for killing this character. */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float BaseExperienceReward{ 200.f };

	/** @brief The base amount of gold to reward for killing this character. */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float BaseGoldReward{ 200.f };

	/** 
	 * @brief The multiplier for experience rewards based on this character's experience
	 *
	 * The idea is to reward more for killing higher-level characters. 
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float ExperienceRewardPerVictimExperienceLevel{ 0.1f };

	/** 
	 * @brief The multiplier for gold rewards based on this character's experience
	 *
	 * The idea is to reward more for killing higher-level characters. 
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float GoldRewardPerVictimExperienceLevel{ 0.05f };

	/** 
	 * @brief The portion of the rewards specifically for the killer.
	 * 
	 * The remaining will be split among allies and the killer as well.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	float RewardPortionForKiller{ 0.5f };

	/** @brief The gameplay effect class to apply to the reward targets when this character dies. */
	UPROPERTY(EditDefaultsOnly, Category = "Reward")
	TSubclassOf<UGameplayEffect> RewardGameplayEffectClass;
	
	/** @brief Gets the list of actors that should receive rewards for killing this character. */
	TArray<AActor*> GetRewardedTargets() const;



};
