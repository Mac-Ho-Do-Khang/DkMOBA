#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkAbilitySystemComponent.generated.h"

/**
 * 
 */
UCLASS()
class UDkAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:

	UDkAbilitySystemComponent();

	/** @brief Applies the full status effects to the owner after respawning. */
	void ApplyFullStatusEffects();

	/** @brief Initializes the owner's base attributes using the specified data table. */
	void InitializeBaseAttributes();

	/** @brief Initializes the ability system component server-side. */
	void ServerInitASC();

	/** @brief Returns the map of active abilities and their corresponding input bindings. */
	const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& GetActiveAbilitiesBindings() const;

private:

	/** 
	 * @brief Applies the initial gameplay effects to the owner. 
	 * 
	 * To be done server-side.
	 */
	void ApplyInitialEffects();

	/** 
	 * @brief Grants the initial abilities to the owner. 
	 * 
	 * To be done server-side.
	 */
	void GrantInitialAbilities();

	/** @brief Applies the specified gameplay effect to the owner server-side */
	void ServerApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, int Level = 1);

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
	 * @brief List of basic abilities and their corresponding input bindings to grant to the 
	 * owner when the ability system component is initialized.
	 *
	 * These abilities are intended to be the core abilities that every character has access to (basic attacks, movement, etc.)
	 * They can also be used to grant passive abilities that should be active from the start of the game.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> BasicAbilitiesBindings;

	/** 
	 * @brief List of active abilities and their corresponding input bindings to grant to the 
	 * owner when the ability system component is initialized.
	 *
	 * These abilities are intended to be the skills specific to the character.
	 * The idea is to grant all of the character's skills right at the beginning, but not making them available 
	 * until the player chooses to unlock them (e.g., by leveling up, learning).
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> ActiveAbilitiesBindings;

	/** 
	 * @brief List of passive abilities to grant to the owner when the ability system component is initialized.
	 *
	 * These abilities are intended to be inevitable passive abilities that every character has access to, 
	 * such as the die ability that handles death logic.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	TArray<TSubclassOf<UGameplayAbility>> PassiveAbilities;

	/** @brief Callback function that is called whenever the owner's Health attribute changes. */
	void OnHealthChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Callback function that is called whenever the owner's Mana attribute changes. */
	void OnManaChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Data table containing the base stats for each character class. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	TObjectPtr<UDataTable> BaseStatsDataTable;

};
