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

private:

	/** 
	 * @brief List of gameplay effects to apply to the owner when the ability system component is initialized.
	 *
	 * These effects are used to initialize the character's attributes, such as health, mana, etc.
	 * They can also be used to apply passive effects or buffs that should be active from the start of the game.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effects")
	TArray<TSubclassOf<UGameplayEffect>> InitialEffects;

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

};
