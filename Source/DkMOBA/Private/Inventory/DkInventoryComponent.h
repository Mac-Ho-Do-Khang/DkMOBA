#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/DkInventoryItem.h"

#include "DkInventoryComponent.generated.h"

class UAbilitySystemComponent;
class UDkPrimaryDA_ShopItem;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnInventoryItemAddedDelegate, const UDkInventoryItem* /*NewItem*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnInventoryItemRemovedDelegate, const FDkInventoryItemHandle& /*RemovedItemHandle*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FDkOnInventoryItemStackCountChangedDelegate, const FDkInventoryItemHandle& /*AssignedItemHandle*/, int /*NewCount*/);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UDkInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	

	UDkInventoryComponent();

	/** @brief Broadcasts when a new inventory item has been added. */
	FDkOnInventoryItemAddedDelegate OnInventoryItemAdded;

	/** @brief Broadcasts when an inventory item has been removed, providing the handle of the removed item. */
	FDkOnInventoryItemRemovedDelegate OnInventoryItemRemoved;

	/** @brief Broadcasts when the stack count of an inventory item has changed, providing the item's handle and new stack count. */
	FDkOnInventoryItemStackCountChangedDelegate OnInventoryItemStackCountChanged;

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

	bool FoundIngredientForItem(const UDkPrimaryDA_ShopItem* ShopItem, TArray<UDkInventoryItem*>& OutFoundIngredientItems) const;

	UDkInventoryItem* TryGetInventoryItemForItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

	/** @brief Retrieves the inventory item instance associated with the given handle */
	UDkInventoryItem* GetInventoryItemByHandle(const FDkInventoryItemHandle& Handle) const;

	/** 
	 * @brief Retrieves an available inventory item instance that can be stacked with the specified shop item,
	 * or `nullptr` if no such stack exists. 
	 */
	UDkInventoryItem* GetAvailableStackForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const;

protected:

	/** @brief Called when the game starts. */
	virtual void BeginPlay() override;

private:

	/** @brief Gets the ability system component associated with the owner of this inventory component. */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> OwnerAbilitySystemComponent;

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

	void CheckInventoryItemCombination(UDkInventoryItem* InventoryItem);

// ----------------------------------------------------------------------------
//								Client-side logic
// ----------------------------------------------------------------------------

	/** @brief Callback when a new inventory item has been added. */
	UFUNCTION(Client, Reliable)
	void ClientInventoryItemAdded(FDkInventoryItemHandle AssignedItemHandle, const UDkPrimaryDA_ShopItem* ShopItem);
	
	/** @brief Callback when the stack count of an inventory item has changed. */
	UFUNCTION(Client, Reliable)
	void ClientInventoryItemStackCountChanged(FDkInventoryItemHandle AssignedItemHandle, int NewStackCount);

	UFUNCTION(Client, Reliable)
	void ClientInventoryItemRemoved(FDkInventoryItemHandle AssignedItemHandle);

};
