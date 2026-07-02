#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbility_GroundTargetedAbility.h"
#include "GameplayEffectTypes.h"

#include "DkGameplayAbility_HealChannel.generated.h"

class ADkHealZoneActor;
class ADkTargetActor_GroundPick;
class UAnimMontage;

/**
 * @brief Gameplay Ability that lets the player place a healing zone on the ground and channel it.
 *
 * Uses interactive ground targeting (friendly-only), then spawns a persistent area actor and
 * periodically heals every friendly actor standing inside it while continuously draining the
 * owner's mana. Ends when the player releases the ability or runs out of mana.
 */
UCLASS()
class UDkGameplayAbility_HealChannel : public UDkGameplayAbility_GroundTargetedAbility
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Overrides the base implementation to stop mana consumption and healing, and clean up the heal zone, when the ability ends. */
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool                                 bReplicateEndAbility,
		bool                                 bWasCancelled) override;

protected:

	/** @brief Overrides the base implementation to restrict ground targeting to friendly actors only. */
	virtual void ConfigureGroundPickTargetActor(ADkTargetActor_GroundPick* SpawnedTargetActor) override;

	/** @brief Overrides the base implementation to spawn the heal zone and begin channeling once a target location is confirmed. */
	virtual void OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle) override;

private:

	/** @brief The animation montage to play while aiming the heal zone. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* HealTargetMontage;

	/** @brief The animation montage to play while holding/channeling the heal zone. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* HealHoldMontage;

	/** @brief The target actor class used for ground picking. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass;

	/** @brief The radius of the heal zone around the targeted point. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float HealZoneRadius{ 400.f };

	/** @brief The maximum distance forward from the camera that the heal zone can be targeted. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float HealZoneDistance{ 2000.f };

	/** @brief The class of the persistent heal zone actor to spawn once the target location is confirmed. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<ADkHealZoneActor> HealZoneClass;

	/** @brief The gameplay effect applied to each friendly actor standing in the zone on every heal tick. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> HealEffectClass;

	/** @brief The interval, in seconds, at which the heal effect is (re-)applied to actors currently in the zone. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float HealTickInterval{ 1.f };

	/** @brief Gameplay effect class applied to the owner on a period while channeling, used to continuously consume mana. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> ManaConsumptionEffectClass;

	/** @brief The currently spawned heal zone actor, kept alive for as long as the ability is held. */
	UPROPERTY()
	ADkHealZoneActor* SpawnedHealZone;

	/**
	 * @brief Cached handle for the mana consumption gameplay effect applied to the owner while channeling,
	 * used to remove the effect when the ability ends.
	 */
	FActiveGameplayEffectHandle ManaConsumptionEffectHandle;

	/** @brief Timer handle for the recurring heal tick, applying the heal effect to actors currently in the zone. */
	FTimerHandle HealTickTimerHandle;

	/** @brief Starts continuously consuming mana and periodically healing actors in the zone. */
	void StartChanneling();

	/** @brief Stops the recurring heal tick and removes the mana consumption effect. */
	void StopChanneling();

	/** @brief Applies the heal effect to every friendly actor currently standing in the heal zone. */
	void TickHeal();

	/** @brief Callback function for when the mana attribute changes, used to end the ability if the mana is depleted. */
	void OnManaChanged(const FOnAttributeChangeData& Data);

};
