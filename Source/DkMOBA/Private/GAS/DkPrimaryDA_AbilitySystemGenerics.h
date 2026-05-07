#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DkPrimaryDA_AbilitySystemGenerics.generated.h"

class UGameplayAbility;
class UGameplayEffect;

/**
 * @brief Primary Data Asset that centralizes shared Ability System configuration for all characters.
 *
 * Stores the list of initial gameplay effects, passive abilities, the death effect,
 * the full-status restore effect, the base stats data table, and the experience curve table.
 */
UCLASS()
class UDkPrimaryDA_AbilitySystemGenerics : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	FORCEINLINE const TArray<TSubclassOf<UGameplayEffect>>& GetInitialEffects() const { return InitialEffects; }
	FORCEINLINE TSubclassOf<UGameplayEffect> GetFullStatusEffect() const { return FullStatusEffect; }
	FORCEINLINE TSubclassOf<UGameplayEffect> GetDeathEffect() const { return DeathEffect; }
	FORCEINLINE const TArray<TSubclassOf<UGameplayAbility>>& GetPassiveAbilities() const { return PassiveAbilities; }
	FORCEINLINE UDataTable* GetBaseStatsDataTable() const { return BaseStatsDataTable; }
	
	/** @brief Gets the experience curve used to determine how much experience is needed for each level. */
	FRealCurve* GetExperienceCurve() const;

private:

	/**
	 * @brief List of gameplay effects to apply to the owner when the ability system component is initialized.
	 *
	 * These effects are used to initialize the character's attributes, such as health, mana, etc.
	 * They can also be used to apply passive effects or buffs that should be active from the start of the game.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effects")
	TArray<TSubclassOf<UGameplayEffect>> InitialEffects;

	/** @brief Gameplay effect to apply to the owner when their health reaches zero. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effects")
	TSubclassOf<UGameplayEffect> DeathEffect;

	/** @brief Gameplay effect to apply to the owner when they are respawned. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effects")
	TSubclassOf<UGameplayEffect> FullStatusEffect;

	/**
	 * @brief List of passive abilities to grant to the owner when the ability system component is initialized.
	 *
	 * These abilities are intended to be inevitable passive abilities that every character has access to,
	 * such as the die ability that handles death logic.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	TArray<TSubclassOf<UGameplayAbility>> PassiveAbilities;

	/** @brief Data table containing the base stats for each character class. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	UDataTable* BaseStatsDataTable;

	UPROPERTY(EditDefaultsOnly, Category = "Level")
	FName ExperienceNeededForLevelRowName{ "ExperienceNeededForLevel" };

	UPROPERTY(EditDefaultsOnly, Category = "Level")
	UCurveTable* ExperienceCurveTable;

};
