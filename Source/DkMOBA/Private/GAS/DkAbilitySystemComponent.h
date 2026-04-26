

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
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

private:

	/** 
	 * @brief List of gameplay effects to apply to the owner when the ability system component is initialized.
	 *
	 * These effects are used to initialize the character's attributes, such as health, mana, etc.
	 * They can also be used to apply passive effects or buffs that should be active from the start of the game.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effects")
	TArray<TSubclassOf<UGameplayEffect>> InitialEffects;
	
};
