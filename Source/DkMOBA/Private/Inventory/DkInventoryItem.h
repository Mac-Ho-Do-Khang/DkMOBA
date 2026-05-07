#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameplayAbilitySpecHandle.h"
#include "GameplayEffectTypes.h"

#include "DkInventoryItem.generated.h"

class UAbilitySystemComponent;
class UDkPrimaryDA_ShopItem;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnAbilityCanCastStateUpdated, bool /*bCanCast*/);

/**
 * @brief Lightweight handle uniquely identifying an inventory item instance within the inventory.
 */
USTRUCT()
struct FDkInventoryItemHandle
{
	GENERATED_BODY()

public:

	FDkInventoryItemHandle();

	/** @brief Creates a new inventory item handle with a unique identifier */
	static FDkInventoryItemHandle CreateNewHandle();

	/** @brief Retrieves an invalid inventory item handle */
	static FDkInventoryItemHandle InvalidHandle();

	/** @brief Checks if the inventory item handle is valid */
	bool IsValid() const;

	/** @brief Retrieves the unique identifier of the inventory item handle */
	uint32 GetHandleId() const { return HandleId; }

private:

	explicit FDkInventoryItemHandle(uint32 InHandleId);

	/** @brief Unique identifier for the inventory item handle */
	UPROPERTY()
	uint32 HandleId;

	/** @brief Generates the next unique handle ID */
	static uint32 GenerateNextHandleId();

	/** @brief Retrieves the invalid handle ID */
	static uint32 GetInvalidHandleId();

};

/** @brief Overload equality operator for `FDkInventoryItemHandle` to compare two handles */
bool operator==(const FDkInventoryItemHandle& Lhs, const FDkInventoryItemHandle& Rhs);

/** @brief Overload hash function for `FDkInventoryItemHandle` to be used in `TMap` or `TSet` */
uint32 GetTypeHash(const FDkInventoryItemHandle& KeyHandle);

/**
 * @brief Runtime representation of a shop item held in the player's inventory.
 *
 * Wraps a reference to the source `UDkPrimaryDA_ShopItem`, manages the granted
 * ability spec handle and active gameplay effect handles, and broadcasts ability
 * cast-state updates to the UI.
 */
UCLASS()
class UDkInventoryItem : public UObject
{
	GENERATED_BODY()

public:

	UDkInventoryItem();

	/** @brief Initializes the inventory item with the given handle and associated shop item data asset */
	void InitializeItem(
		const FDkInventoryItemHandle& NewHandle, 
		const UDkPrimaryDA_ShopItem*  NewShopItem,
		UAbilitySystemComponent*	  AbilitySystemComponent
	);

	FDkOnAbilityCanCastStateUpdated OnAbilityCanCastStateUpdated;

	/** @brief Retrieves the shop item data asset associated with this inventory item */
	const UDkPrimaryDA_ShopItem* GetShopItem() const { return ShopItem; }

	/** @brief Retrieves the unique handle for this inventory item */
	FDkInventoryItemHandle GetHandle() const { return Handle; }

	/** @brief Checks if the inventory item is valid by verifying its handle and associated shop item */
	bool IsValid() const;

	/** @brief Removes the gameplay effect and revokes the granted ability associated with this inventory item when unequipped */
	void RemoveGASModifications();

	/** @brief Attempts to activate the granted ability associated with this inventory item */
	bool TryActivateGrantedAbility();

	/** @brief Applies the gameplay effect associated with consuming this inventory item, if any */
	void ApplyConsumeEffects();

	/** @brief Gets the number of items in the stack, if this item is stackable */
	int GetStackCount() const;

	/** @brief Sets the stack count for this item. */
	bool SetStackCount(int NewStackCount);

	/** 
	 * @brief Increments the stack count by one, if this item is stackable. 
	 * 
	 * @return `true` if stack count was successfully incremented.
	 */
	bool IncrementStackCount();

	/** 
	 * @brief Decrements the stack count by one. 
	 * 
	 * @return `false` if stack count <= 0 after decrementing, indicating the item should be removed from inventory. 
	 */
	bool DecrementStackCount();

	/** @brief Sets the slot number in the inventory where this item is located */
	void SetSlotNumber(int NewSlotNumber);

	/** @brief Gets the slot number in the inventory where this item is located */
	int GetSlotNumber() const { return SlotNumber; }

	/** @brief Whether this item has reached the maximum stack count defined in the shop item data asset */
	bool IsStackFull() const;

	/** @brief Checks if this inventory item corresponds to the specified shop item data asset */
	bool IsForShopItem(const UDkPrimaryDA_ShopItem* ShopItemToCheck) const;

	/** @brief Checks if an ability is the same as the one granted by this inventory item. */
	bool IsGrantingAbility(TSubclassOf<UGameplayAbility> AbilityToCheck) const;

	/** @brief Checks if this inventory item grants any ability. */
	bool IsGrantingAnyAbility() const;

	/** @brief Gets the remaining cooldown time for the granted ability, if any. */
	float GetAbilityCooldownRemaining() const;

	/** @brief Gets the total cooldown duration for the granted ability, if any. */
	float GetAbilityCooldownDuration() const;
	
	/** @brief Gets the mana cost for activating the granted ability, if any. */
	float GetAbilityCooldownManaCost() const;

	/** @brief Checks if the granted ability associated with this inventory item can currently be activated. */
	bool CanCastGrantedAbility() const;

	/** @brief Gets the handle for the granted ability associated with this inventory item, if any. */
	FGameplayAbilitySpecHandle GetGrantedAbilitySpecHandle();

	/** @brief Sets the handle for the granted ability associated with this inventory item. */
	void SetGrantedAbilitySpecHandle(FGameplayAbilitySpecHandle NewGrantedAbilitySpecHandle);

private:

	/** @brief Cached ability system component of the owner character. */
	UAbilitySystemComponent* OwnerAbilitySystemComponent;

	/** @brief Applies the gameplay effect and grants the ability associated with this inventory item when equipped */
	void ApplyGASModifications();

	/** @brief The unique handle for this inventory item */
	FDkInventoryItemHandle Handle;

	/** @brief The number of items in the stack, if this item is stackable */
	int StackCount;

	/** @brief The slot number in the inventory where this item is located, used for UI display and management */
	int SlotNumber;

	/** @brief The shop item data asset associated with this inventory item */
	UPROPERTY()
	const UDkPrimaryDA_ShopItem* ShopItem;

	/** @brief Cached handle for the gameplay effect applied when this item is equipped, used for later removal */
	FActiveGameplayEffectHandle AppliedEquipEffectHandle;

	/** @brief Cached handle for the gameplay ability granted when this item is equipped, used for later removal */
	FGameplayAbilitySpecHandle GrantedAbilitySpecHandle;

	/** @brief Callback function that is triggered when the mana attribute is updated. */
	void OnManaUpdated(const FOnAttributeChangeData& Data);
	
};
