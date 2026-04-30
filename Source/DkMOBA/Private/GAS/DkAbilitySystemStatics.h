// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

#include "DkAbilitySystemStatics.generated.h"

class UGameplayAbility;

/**
 * 
 */
UCLASS()
class UDkAbilitySystemStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** @brief Checks if the specified actor is a player character. */
	static bool IsPlayerCharacter(const AActor* Actor);

	/** @brief Gets the gameplay tag associated with basic attack abilities. */
	static FGameplayTag GetBasicAttackAbilityTag();

	/** @brief Gets the gameplay tag associated with the input action for pressing the basic attack button. */
	static FGameplayTag GetBasicAttackInputPressedTag();

	/** @brief Gets the gameplay tag associated with status of being dead. */
	static FGameplayTag GetStatusDeadTag();

	/** @brief Gets the gameplay tag associated with status of being stunned. */
	static FGameplayTag GetStatusStunnedTag();

	/** @brief Gets the gameplay tag associated with status of aiming. */
	static FGameplayTag GetStatusAimingTag();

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

	/** @brief Retrieves the raw cooldown duration for the specified ability. */
	static float GetStaticCooldownDurationForAbility(const UGameplayAbility* Ability);

	/** @brief Retrieves the raw cost for the specified ability. */
	static float GetStaticCostForAbility(const UGameplayAbility* Ability);

};
