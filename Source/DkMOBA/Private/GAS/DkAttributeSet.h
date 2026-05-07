#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"

#include "DkAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
		GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * @brief Attribute set containing core gameplay attributes shared by all characters.
 *
 * Includes Health, MaxHealth, Mana, MaxMana, Damage, Armor, MoveSpeed, and cached
 * percentage values. Clamps values in `PreAttributeChange` and handles death logic
 * plus health and mana rescaling in `PostGameplayEffectExecute`.
 */
UCLASS()
class UDkAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:

	ATTRIBUTE_ACCESSORS(UDkAttributeSet, Health);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, MaxHealth);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, Mana);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, MaxMana);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, Damage);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, Armor);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, MoveSpeed);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, CachedHealthPercent);
	ATTRIBUTE_ACCESSORS(UDkAttributeSet, CachedManaPercent);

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

	/** 
	 * @brief Rescales the current health of the character based on the new max health, 
	 * to maintain the same health percentage upon levelling up.
	 */
	void RescaleHealthOnMaxHealthChanged();

	/** 
	 * @brief Rescales the current mana of the character based on the new max mana, 
	 * to maintain the same mana percentage upon levelling up.
	 */
	void RescaleManaOnMaxManaChanged();
	
private:

// ----------------------------------------------------------------------------
//							Attributes Declaration
// ----------------------------------------------------------------------------

	/** @brief The current health of the character */
	UPROPERTY(ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;

	/** @brief The maximum health of the character */
	UPROPERTY(ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;

	/** @brief The current mana of the character */
	UPROPERTY(ReplicatedUsing = OnRep_Mana)
	FGameplayAttributeData Mana;

	/** @brief The maximum mana of the character */
	UPROPERTY(ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;

	/** @brief The damage of the character attack */
	UPROPERTY(ReplicatedUsing = OnRep_Damage)
	FGameplayAttributeData Damage;

	/** @brief The armor of the character */
	UPROPERTY(ReplicatedUsing = OnRep_Armor)
	FGameplayAttributeData Armor;

	/** @brief The move speed of the character */
	UPROPERTY(ReplicatedUsing = OnRep_MoveSpeed)
	FGameplayAttributeData MoveSpeed;

	/**
	 * @brief The cached health percentage of the character, to be applied when the character levels up, 
	 * so that the health increases relative to max health increases.
	 *
	 * Need not be replicated since it is only used for server-side calculations only
	 */
	UPROPERTY()
	FGameplayAttributeData CachedHealthPercent;

	/**
	 * @brief The cached mana percentage of the character, to be applied when the character levels up, 
	 * so that the mana increases relative to max mana increases.
	 *
	 * Need not be replicated since it is only used for server-side calculations only
	 */
	UPROPERTY()
	FGameplayAttributeData CachedManaPercent;

// ----------------------------------------------------------------------------
//					Attributes Replication Notification Callbacks
// ----------------------------------------------------------------------------

	/** @brief Called on clients when the `Health` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `MaxHealth` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Mana` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `MaxMana` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Damage` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Damage(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `Armor` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Armor(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the `MoveSpeed` attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MoveSpeed(const FGameplayAttributeData& OldValue);
};
