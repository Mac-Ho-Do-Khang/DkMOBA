#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkAbilitySystemComponent.generated.h"

class UDkPrimaryDA_AbilitySystemGenerics;

/**
 * @brief Custom Ability System Component extending GAS with project-specific initialization,
 * ability upgrade mechanics, and attribute monitoring.
 *
 * Manages both basic and active ability bindings, applies initial effects and passive
 * abilities on server initialization, and exposes RPC helpers for upgrading ability levels.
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

	/** @brief Checks if the owner has reached the maximum level. */
	bool IsAtMaxLevel() const;

	/** 
	 * @brief Upgrades the ability associated with the specified input ID by granting the next level of that ability to the owner.
	 * 
	 * To be called by the owning character when the player chooses to upgrade an ability (e.g., by leveling up, learning).
	 * The actual logic for determining which ability to grant and at what level will be handled server-side in the 
	 * implementation of this function.
	 */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerUpgradeAbilityWithInputID(EDkAbilityInputID AbilityInputID);

	/** @brief Callback function that is called whenever an ability's level is upgraded */
	UFUNCTION(Client, Reliable)
	void ClientAbilitySpecLevelUpgraded(FGameplayAbilitySpecHandle UpdatedAbilitySpecHandle, int NewLevel);

private:

	/** @brief Data asset containing the initial gameplay effects, passive abilities, and base stats data table. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Abilities")
	UDkPrimaryDA_AbilitySystemGenerics* AbilitySystemGenericsData;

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

	/** @brief Callback function that is called whenever the owner's Health attribute changes. */
	void OnHealthChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Callback function that is called whenever the owner's Mana attribute changes. */
	void OnManaChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Callback function that is called whenever the owner's Experience attribute changes. */
	void OnPlayerExperienceChanged(const FOnAttributeChangeData& ChangedData);
};
