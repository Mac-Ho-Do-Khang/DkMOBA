#pragma once

#include "CoreMinimal.h"
#include "GAS/DkAttributeSet.h"

#include "DkPlayerAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
		GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * @brief Attribute set extending the base set with player-exclusive progression attributes.
 *
 * Adds Intelligence, Strength, growth rates, Experience, Level, UpgradePoints, Gold,
 * and level-boundary attributes. Handles level-up logic and attribute rescaling in
 * `PostGameplayEffectExecute`.
 */
UCLASS()
class UDkPlayerAttributeSet : public UDkAttributeSet
{
	GENERATED_BODY()

public:

	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, Intelligence);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, Strength);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, StrengthGrowthRate);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, Experience);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, IntelligenceGrowthRate);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, PrevLevelExperience);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, NextLevelExperience);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, Level);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, UpgradePoints);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, MaxLevel);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, MaxLevelExperience);
	ATTRIBUTE_ACCESSORS(UDkPlayerAttributeSet, Gold);

	/** @brief Specifies which attributes should be replicated to clients. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** 
	 * @brief Handles changes to attributes before they are applied.
	 * 
	 * Called just before any modification happens to an attribute.
	 * Source of modification can be anything apart from Modifier and Execution.
	 * 
	 * These functions are called just before modifications to an Attribute. They are intended to enforce rules 
	 * on the Attribute's value, such as "Health must be between 0 and MaxHealth", and should not trigger in-game 
	 * reactions to Attribute changes.
	 * 
	 * @param Attribute The attribute that is being modified.
	 * @param NewValue  The new value that is being applied to the attribute. 
	 * This is a mutable reference, so we can clamp or modify the value as needed.
	 */
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	/**
	 * @brief Handles changes to attributes after they are applied.
	 * 
	 * Immediately after modifying an Attribute's value (via Modifiers, Executions, etc.), this function can react 
	 * to the change. This often includes clamping the final value of the Attribute or triggering an in-game reaction 
	 * to the new value, like dying when the "health" Attribute falls to zero.
	 *
	 * @param Data The data associated with the gameplay effect modification.
	 */
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
private:

// ----------------------------------------------------------------------------
//							Attributes Declaration
// ----------------------------------------------------------------------------

	/** @brief The intelligence attribute of the player */
	UPROPERTY(ReplicatedUsing = OnRep_Intelligence)
	FGameplayAttributeData Intelligence;

	/** 
	 * @brief The growth rate of the intelligence attribute per level
	 * 
	 * Need not be replicated since it's a static value that doesn't change throughout the game, and is only used
	 * for calculating the increase in intelligence when the player levels up, which is done server-side.
	 */
	UPROPERTY()
	FGameplayAttributeData IntelligenceGrowthRate;

	/** @brief The strength attribute of the player */
	UPROPERTY(ReplicatedUsing = OnRep_Strength)
	FGameplayAttributeData Strength;

	/** 
	 * @brief The growth rate of the strength attribute per level 
	 * 
	 * Need not be replicated since it's a static value that doesn't change throughout the game, and is only used 
	 * for calculating the increase in strength when the player levels up, which is done server-side.
	 */
	UPROPERTY()
	FGameplayAttributeData StrengthGrowthRate;

	/** @brief The current experience points of the player */
	UPROPERTY(ReplicatedUsing = OnRep_Experience)
	FGameplayAttributeData Experience;

	/** @brief The experience points required for the previous level */
	UPROPERTY(ReplicatedUsing = OnRep_PrevLevelExperience)
	FGameplayAttributeData PrevLevelExperience;

	/** @brief The experience points required for the next level */
	UPROPERTY(ReplicatedUsing = OnRep_NextLevelExperience)
	FGameplayAttributeData NextLevelExperience;

	/** @brief The current level of the player */
	UPROPERTY(ReplicatedUsing = OnRep_Level)
	FGameplayAttributeData Level;

	/** @brief The amount of upgrade points the player has, used for learning abilities */
	UPROPERTY(ReplicatedUsing = OnRep_UpgradePoints)
	FGameplayAttributeData UpgradePoints;

	/** @brief The maximum level the player can reach */
	UPROPERTY(ReplicatedUsing = OnRep_MaxLevel)
	FGameplayAttributeData MaxLevel;

	/** @brief The experience points required to reach the maximum level */
	UPROPERTY(ReplicatedUsing = OnRep_MaxLevelExperience)
	FGameplayAttributeData MaxLevelExperience;

	/** @brief The amount of gold the player has */
	UPROPERTY(ReplicatedUsing = OnRep_Gold)
	FGameplayAttributeData Gold;

// ----------------------------------------------------------------------------
//					Attributes Replication Notification Callbacks
// ----------------------------------------------------------------------------

	/** @brief Called on clients when the `Intelligence` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Intelligence(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Strength` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Experience` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Experience(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `PrevLevelExperience` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_PrevLevelExperience(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `NextLevelExperience` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_NextLevelExperience(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Level` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Level(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `UpgradePoints` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_UpgradePoints(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `MaxLevel` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MaxLevel(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `MaxLevelExperience` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MaxLevelExperience(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Gold` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Gold(const FGameplayAttributeData& OldValue);
};