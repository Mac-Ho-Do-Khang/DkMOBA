// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameplayEffectTypes.h"

#include "DkAbilitySystemStatics.generated.h"

struct FGameplayAbilitySpec;
class UGameplayAbility;

/**
 * @brief Static helper library providing GAS-related query utilities accessible from both C++ and Blueprints.
 */
UCLASS()
class UDkAbilitySystemStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** @brief Checks if the specified actor has the given gameplay tag. */
	static bool DoesActorHaveTag(const AActor* Actor, const FGameplayTag& TagToCheck);

	/** @brief Checks if the specified actor is a player character. */
	static bool IsPlayerCharacter(const AActor* Actor);

	/** @brief Checks if the specified actor is dead. */
	static bool IsActorDead(const AActor* Actor);

	/** @brief Checks if the specified ability has reached its maximum level. */
	static bool IsAbilityAtMaxLevel(const FGameplayAbilitySpec& AbilitySpec);

	/** @brief Returns `true` if the specified ability can be activated based on its cost, `false` otherwise. */
	static bool CheckCostForAbility(
		const FGameplayAbilitySpec&		AbilitySpec, 
		const UAbilitySystemComponent&  AbilitySystemComponent
	);

	/** @brief Returns `true` if the specified ability can be activated based on its cooldown, `false` otherwise. */
	static bool CheckStaticCostForAbility(
		const UGameplayAbility*			AbilityCDO,
		const UAbilitySystemComponent&  AbilitySystemComponent
	);

	/** @brief Gets the gameplay tag associated with basic attack abilities. */
	static FGameplayTag GetBasicAttackAbilityTag();

	/** @brief Gets the gameplay tag associated with the input action for pressing the basic attack button. */
	static FGameplayTag GetBasicAttackInputPressedTag();

	/** @brief Gets the gameplay tag associated with the input action for releasing the basic attack button. */
	static FGameplayTag GetBasicAttackInputReleasedTag();

	/** @brief Gets the gameplay tag associated with status of being dead. */
	static FGameplayTag GetStatusDeadTag();

	/** @brief Gets the gameplay tag associated with status of being stunned. */
	static FGameplayTag GetStatusStunnedTag();

	/** @brief Gets the gameplay tag associated with status of aiming. */
	static FGameplayTag GetStatusAimingTag();

	/** 
	 * @brief Gets the gameplay tag associated with status of focusing.
	 * 
	 * While focusing, player cannot move as implemented in ADkPlayerCharacter::HandleMoveInput
	 */
	static FGameplayTag GetStatusFocusingTag();

	/** @brief Gets the gameplay tag associated with status of showing crosshair. */
	static FGameplayTag GetStatusAimingCrosshairTag();

	/** @brief Gets the gameplay tag associated with the camera shake gameplay cue. */
	static FGameplayTag GetCameraShakeGameplayCueTag();

	/** @brief Gets the gameplay tag associated with the full health status. */
	static FGameplayTag GetStatusHealthFullTag();
	
	/** @brief Gets the gameplay tag associated with the empty health status. */
	static FGameplayTag GetStatusHealthEmptyTag();

	/** @brief Gets the gameplay tag associated with the full mana status. */
	static FGameplayTag GetStatusManaFullTag();

	/** @brief Gets the gameplay tag associated with the empty mana status. */
	static FGameplayTag GetStatusManaEmptyTag();

	/** @brief Gets the gameplay tag associated with the player role, to distinguish from non-player characters. */
	static FGameplayTag GetPlayerRoleTag();

	/** @brief Gets the gameplay tag associated with experience attribute, to be used for set-by-caller values in gameplay effects. */
	static FGameplayTag GetAttributeExperienceTag();

	/** @brief Gets the gameplay tag associated with gold attribute, to be used for set-by-caller values in gameplay effects. */
	static FGameplayTag GetAttributeGoldTag();

	/** @brief Gets the gameplay tag associated with the event of updating the target for certain abilities. */
	static FGameplayTag GetAbilityTargetUpdatedTag();

	/** 
	 * @brief Retrieves the raw cooldown duration for the specified ability, which is solely defined 
	 * in the ability's cooldown gameplay effect.
	 * 
	 * This does not take into account any dynamic modifications, thus independent from the current 
	 * state of the ability or the owning character
	 */
	static float GetStaticCooldownDurationForAbility(const UGameplayAbility* Ability);

	/** 
	 * @brief Retrieves the raw mana cost for the specified ability, which is solely defined in the 
	 * ability's cost gameplay effect.
	 * 
	 * This does not take into account any dynamic modifications, thus independent from the current 
	 * state of the ability or the owning character
	 */
	static float GetStaticManaCostForAbility(const UGameplayAbility* Ability);

	/** @brief Retrieves the cooldown duration for the specified ability. */
	static float GetManaCostForAbility(
		const UGameplayAbility*			AbilityCDO,
		const UAbilitySystemComponent&  AbilitySystemComponent,
		int								AbilityLevel
	);

	/** @brief Retrieves the cooldown duration for the specified ability. */
	static float GetCooldownDurationForAbility(
		const UGameplayAbility*			AbilityCDO,
		const UAbilitySystemComponent&  AbilitySystemComponent,
		int								AbilityLevel
	);

	/** @brief Retrieves the remaining cooldown time for the specified ability. */
	static float GetCooldownRemainingForAbility(
		const UGameplayAbility*			AbilityCDO,
		const UAbilitySystemComponent&  AbilitySystemComponent
	);

};
