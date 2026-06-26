#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkGameplayAbility_GroundBlast.generated.h"

class ADkTargetActor_GroundPick;
class UAnimMontage;

/**
 * @brief Gameplay Ability that lets the player aim and trigger an area-of-effect ground blast.
 *
 * Uses `ADkTargetActor_GroundPick` for interactive ground targeting, then plays a
 * cast montage and applies radial damage to all targets within the blast area.
 */
UCLASS()
class UDkGameplayAbility_GroundBlast : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_GroundBlast();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

private:

	/** @brief The gameplay event tag that corresponds to this ability's cue. */
	UPROPERTY(EditDefaultsOnly, Category = "Ability")
	FGameplayTag BlastGameplayCueTag;

	/** @brief The animation montage to play when the ability is activated. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* BlastTargetMontage;

	/** @brief The animation montage to play when the blast is cast (after target confirmation). */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* BlastCastMontage;

	/** @brief The target actor class used for ground picking. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass;

	/** @brief The radius of the blast area around the targeted point. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float BlastAreaRadius{ 300.f };

	/** @brief The maximum distance forward from the camera that the blast can be targeted. */
	UPROPERTY(EditDefaultsOnly, Category = "Targetting")
	float BlastDistance{ 2000.f };

	/** @brief The damage effect definition applied to all actors within the blast area upon detonation. */
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	FDkGenericDamageEffectDef BlastDamageEffectDef;

	/** 
	 * @brief Callback function for when the ground pick target data is confirmed by the player.
	 * 
	 * Actual damage to the ground-picked targets is applied here.
	 */
	UFUNCTION()
	void OnTargetPickConfirmed(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

	/** @brief Callback function for when the ground pick target data is cancelled by the player. */
	UFUNCTION()
	void OnTargetPickCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

};
