// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

#include "DkAbilitySystemStatics.generated.h"

/**
 * 
 */
UCLASS()
class UDkAbilitySystemStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** @brief Gets the gameplay tag associated with basic attack abilities. */
	static FGameplayTag GetBasicAttackAbilityTag();

	/** @brief Gets the gameplay tag associated with the input action for pressing the basic attack button. */
	static FGameplayTag GetBasicAttackInputPressedTag();

	/** @brief Gets the gameplay tag associated with status of being dead. */
	static FGameplayTag GetStatusDeadTag();

	/** @brief Gets the gameplay tag associated with status of being stunned. */
	static FGameplayTag GetStatusStunnedTag();

};
