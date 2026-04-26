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
 * 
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

	/** @brief Overrides the base implementation to specify which attributes should be replicated to clients. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
private:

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

	/** @brief Called on clients when the Health attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the MaxHealth attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the Mana attribute is replicated from the server */
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	/** @brief Called on clients when the MaxMana attribute is replicated from the server */
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);
};
