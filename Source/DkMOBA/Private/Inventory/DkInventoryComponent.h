#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/DkInventoryItem.h"

#include "DkInventoryComponent.generated.h"

class UAbilitySystemComponent;
class UDkPrimaryDA_ShopItem;
class UGameplayAbility;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnInventoryItemAddedDelegate, const UDkInventoryItem* /*NewItem*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnInventoryItemRemovedDelegate, const FDkInventoryItemHandle& /*RemovedItemHandle*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FDkOnInventoryItemStackCountChangedDelegate, const FDkInventoryItemHandle& /*AssignedItemHandle*/, int /*NewCount*/);
DECLARE_MULTICAST_DELEGATE_ThreeParams(FDkOnInventoryItemAbilityCommitedDelegate, const FDkInventoryItemHandle& /*AssignedItemHandle*/, float /*CooldownDuration*/, float /*CooldownRemaining*/);

/**
 * @brief Actor component managing the player's inventory of shop items and their associated abilities.
 *
 * Handles purchasing, selling, stacking, slot assignment, and ability activation for
 * inventory items. Broadcasts delegates for UI updates when items are added, removed,
 * their stack count changes, or their ability cooldowns update.
 * 
 * @bug The entire stack of stackable items will be consumed when that item is used as ingredient for a combination item, 
 * even if the shop item data asset specifies that only one item should be consumed.
 * 
 * @todo Disallow combination items from being purchased directly and enforce that they can only be obtained by combining their ingredients.
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UDkInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UDkInventoryComponent();

	FDkOnInventoryItemAddedDelegate OnInventoryItemAdded;
	FDkOnInventoryItemRemovedDelegate OnInventoryItemRemoved;
	FDkOnInventoryItemStackCountChangedDelegate OnInventoryItemStackCountChanged;
	FDkOnInventoryItemAbilityCommitedDelegate OnInventoryItemAbilityCommited;

	/** @brief Attempts to activate the inventory item associated with the given handle, applying its effects if activation is successful. */
	void TryActivateInventoryItem(const FDkInventoryItemHandle& ItemHandle);

	/** @brief Attempts to purchase the specified shop item by checking if the owner has enough gold and then applying the item's effects if the purchase is successful. */
	void TryPurchaseShopItem(const UDkPrimaryDA_ShopItem* ShopItem);

	/** @brief Attempts to sell the inventory item associated with the given handle. */
	void SellInventoryItem(const FDkInventoryItemHandle& ItemHandle);

	/** @brief Returns the current amount of gold the owner of this inventory component has. */
	float GetGoldAmount() const;

	/** @brief Returns the maximum number of items that can be held in the inventory at once. */
	int GetCapacity() const;

	/** @brief Checks if all inventory slots are currently occupied. */
	bool IsAllSlotsOccupied() const;

	/** @brief Checks if the inventory is full for the specified shop item, taking into account stackable items. */
	bool IsInventoryFullForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

	void ItemSlotChanged(const FDkInventoryItemHandle& Handle, int NewSlotNumber);

	/** 
	 * @brief Retrieves the inventory item instances that can be used as ingredients for the specified shop item.
	 * 
	 * @param ShopItem				  The shop item for which to find ingredient items in the inventory.
	 * @param OutFoundIngredientItems An array that will be populated with pointers to the inventory items that can 
	 *								  be used as ingredients for the specified shop item.
	 * @param ExcludedIngredientItems An optional array of shop items to exclude from consideration as ingredients, 
	 *								  used to prevent infinite recursion when checking for item combinations.
	 */
	bool FindIngredientForItem(
		const UDkPrimaryDA_ShopItem*				ShopItem, 
		TArray<UDkInventoryItem*>&					OutFoundIngredientItems,
		const TArray<const UDkPrimaryDA_ShopItem*>& ExcludedIngredientItems = TArray<const UDkPrimaryDA_ShopItem*>()
	) const;

	/** @brief Retrieves the inventory item instance associated with the given shop item. */
	UDkInventoryItem* TryGetInventoryItemForItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

	/** @brief Retrieves the inventory item instance associated with the given handle */
	UDkInventoryItem* GetInventoryItemByHandle(const FDkInventoryItemHandle& Handle) const;

	/** 
	 * @brief Retrieves an available inventory item instance that can be stacked with the specified shop item,
	 * or `nullptr` if no such stack exists. 
	 */
	UDkInventoryItem* GetAvailableStackForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

	/** @brief Attempts to activate the inventory item located in the specified slot number, if any. */
	void TryActivateInventoryItemInSlot(int SlotNumber);

protected:

	/** @brief Called when the game starts. */
	virtual void BeginPlay() override;

private:

	/** @brief Gets the ability system component associated with the owner of this inventory component. */
	UPROPERTY()
	UAbilitySystemComponent* OwnerAbilitySystemComponent;

	/** 
	 * @brief A mapping of inventory item handles to their corresponding inventory item instances
	 * 
	 * This allows for efficient management and retrieval of items in the inventory. 
	 */
	UPROPERTY()
	TMap<FDkInventoryItemHandle, UDkInventoryItem*> InventoryMap;

	/** @brief The maximum number of items that can be held in the inventory at once. */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	int Capacity{ 6 };

	/** @brief Callback for when an ability is committed, used to handle inventory item activations that are triggered by abilities. */
	void OnAbilityCommitted(UGameplayAbility* CommitedAbility);

// ----------------------------------------------------------------------------
//								Server-side logic
// ----------------------------------------------------------------------------
		
private:

	/** @brief Validates the purchase and deducts gold from the owner */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerPurchaseShopItem(const UDkPrimaryDA_ShopItem* ShopItem);

	/** @brief Grants the purchased shop item to the owner, adding it to the inventory and applying its effects */
	void ServerGrantShopItemToOwner(const UDkPrimaryDA_ShopItem* NewShopItem);

	/** @brief Validates the activation of the inventory item and applies its effects if valid */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerActivateInventoryItem(FDkInventoryItemHandle ItemHandle);

	/** @brief Validates the sale of the inventory item and adds gold to the owner if valid */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSellInventoryItem(FDkInventoryItemHandle ItemHandle);

	/** @brief Validates the consumption of the inventory item and applies its consume effects if valid */
	void ServerConsumeInventoryItem(UDkInventoryItem* InventoryItem);

	/** @brief Validates the removal of the inventory item and removes its effects if valid */
	void ServerRemoveInventoryItem(UDkInventoryItem* InventoryItem);

	/** 
	 * @brief Checks if the new shop item can be combined with any existing items in the inventory, and if so, 
	 * performs the combination by removing the ingredient items and granting the new combination item to the owner. 
	 */
	bool TryInventoryItemCombination(const UDkPrimaryDA_ShopItem* NewShopItem);

// ----------------------------------------------------------------------------
//								Client-side logic
// ----------------------------------------------------------------------------

	/** @brief Callback when a new inventory item has been added. */
	UFUNCTION(Client, Reliable)
	void ClientInventoryItemAdded(
		FDkInventoryItemHandle	      AssignedItemHandle, 
		const UDkPrimaryDA_ShopItem*  ShopItem,
		FGameplayAbilitySpecHandle	  GrantedAbilityHandle
	);
	
	/** @brief Callback when the stack count of an inventory item has changed. */
	UFUNCTION(Client, Reliable)
	void ClientInventoryItemStackCountChanged(FDkInventoryItemHandle AssignedItemHandle, int NewStackCount);

	UFUNCTION(Client, Reliable)
	void ClientInventoryItemRemoved(FDkInventoryItemHandle AssignedItemHandle);

};
