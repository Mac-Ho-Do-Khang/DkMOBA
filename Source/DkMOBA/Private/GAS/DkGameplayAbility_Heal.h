#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbility_GroundTargetedAbility.h"

#include "DkGameplayAbility_Heal.generated.h"

class ADkTargetActor_GroundPick;
class UAnimMontage;

/**
 * @brief Gameplay Ability that lets the player aim and trigger a one-time area-of-effect heal.
 *
 * Uses interactive ground targeting (friendly-only), then plays a cast montage and applies a
 * heal effect to all targets within the area, ending immediately once cast.
 */
UCLASS()
class UDkGameplayAbility_Heal : public UDkGameplayAbility_GroundTargetedAbility
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

protected:

	/** @brief Overrides the base implementation to restrict ground targeting to friendly actors only. */
	virtual void ConfigureGroundPickTargetActor(ADkTargetActor_GroundPick* SpawnedTargetActor) override;

	/** @brief Overrides the base implementation to apply the heal effect to the picked targets once confirmed. */
	virtual void OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle) override;

private:

	/** @brief The gameplay event tag that corresponds to this ability's cue. */
	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	FGameplayTag HealGameplayCueTag;

	/** @brief The animation montage to play when the ability is activated. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* HealTargetMontage;

	/** @brief The animation montage to play when the heal is cast (after target confirmation). */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* HealCastMontage;

	/** @brief The target actor class used for ground picking. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass;

	/** @brief The radius of the heal area around the targeted point. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float HealAreaRadius{ 300.f };

	/** @brief The maximum distance forward from the camera that the heal can be targeted. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float HealDistance{ 2000.f };

	/** @brief The gameplay effect applied to all friendly targets within the heal area. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> HealEffectClass;

};
