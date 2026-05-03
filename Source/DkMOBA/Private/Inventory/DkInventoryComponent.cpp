#include "Inventory/DkInventoryComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkPlayerAttributeSet.h"
#include "Framework/DkAssetManager.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

UDkInventoryComponent::UDkInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDkInventoryComponent::TryActivateInventoryItem(const FDkInventoryItemHandle& ItemHandle)
{
	UDkInventoryItem* InventoryItem{ GetInventoryItemByHandle(ItemHandle) };
	if (!InventoryItem)
	{
		return;
	}

	ServerActivateInventoryItem(ItemHandle);
}

void UDkInventoryComponent::TryPurchaseShopItem(const UDkPrimaryDA_ShopItem* ShopItem)
{
	if (!OwnerAbilitySystemComponent)
	{
		return;
	}

	ServerPurchaseShopItem(ShopItem);
}

void UDkInventoryComponent::SellInventoryItem(const FDkInventoryItemHandle& ItemHandle)
{
	ServerSellInventoryItem(ItemHandle);
}

float UDkInventoryComponent::GetGoldAmount() const
{
	bool bGoldAttributeFound{ false };

	if (OwnerAbilitySystemComponent)
	{
		float CurrentGold{
			OwnerAbilitySystemComponent->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetGoldAttribute(), bGoldAttributeFound)
		};

		if (bGoldAttributeFound)
		{
			return CurrentGold;
		}
	}

	return 0.f;
}

int UDkInventoryComponent::GetCapacity() const
{
	return Capacity;
}

bool UDkInventoryComponent::IsAllSlotsOccupied() const
{
	return InventoryMap.Num() >= Capacity;
}

bool UDkInventoryComponent::IsInventoryFullForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const
{
	if (!ShopItem)
	{
		return false;
	}

	if (IsAllSlotsOccupied())
	{
		return GetAvailableStackForShopItem(ShopItem) == nullptr;
	}

	return false;
}

void UDkInventoryComponent::ItemSlotChanged(const FDkInventoryItemHandle& Handle, int NewSlotNumber)
{
	if (UDkInventoryItem* FoundInventoryItem{ GetInventoryItemByHandle(Handle) })
	{
		FoundInventoryItem->SetSlotNumber(NewSlotNumber);
	}
}

bool UDkInventoryComponent::FoundIngredientForItem(
	const UDkPrimaryDA_ShopItem* ShopItem, 
	TArray<UDkInventoryItem*>&   OutFoundIngredientItems) const
{
	const FDkShopItemCollection* IngredientCollection{ UDkAssetManager::Get().GetIngredientsForShopItem(ShopItem) };
	if (!IngredientCollection)
	{
		return false;
	}

	bool bAllIngredientsFound{ true };

	for (const UDkPrimaryDA_ShopItem* IngredientItem : IngredientCollection->GetShopItems())
	{
		UDkInventoryItem* FoundItem{ TryGetInventoryItemForItem(IngredientItem) };
		if (!FoundItem)
		{
			bAllIngredientsFound = false;
		}
		else
		{
			OutFoundIngredientItems.Add(FoundItem);
		}
	}

	return bAllIngredientsFound;
}

UDkInventoryItem* UDkInventoryComponent::TryGetInventoryItemForItem(const UDkPrimaryDA_ShopItem* ShopItem) const
{
	if (!ShopItem)
	{
		return nullptr;
	}

	for (const TPair<FDkInventoryItemHandle, UDkInventoryItem*>& InventoryEntry : InventoryMap)
	{
		UDkInventoryItem* InventoryItem{ InventoryEntry.Value };
		if (InventoryItem && InventoryItem->GetShopItem() == ShopItem)
		{
			return InventoryItem;
		}
	}

	return nullptr;
}

UDkInventoryItem* UDkInventoryComponent::GetInventoryItemByHandle(const FDkInventoryItemHandle& Handle) const
{
	UDkInventoryItem* const* FoundItemPtr{ InventoryMap.Find(Handle) };
	return FoundItemPtr ? *FoundItemPtr : nullptr;
}

UDkInventoryItem* UDkInventoryComponent::GetAvailableStackForShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const
{
	if (!ShopItem->IsStackable())
	{
		return nullptr;
	}

	for (const TPair<FDkInventoryItemHandle, UDkInventoryItem*>& InventoryEntry : InventoryMap)
	{
		UDkInventoryItem* InventoryItem{ InventoryEntry.Value };
		if (InventoryItem->IsForShopItem(ShopItem) && !InventoryItem->IsStackFull())
		{
			return InventoryItem;
		}
	}

	return nullptr;
}

void UDkInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());
}

void UDkInventoryComponent::ServerGrantShopItemToOwner(const UDkPrimaryDA_ShopItem* NewShopItem)
{
	if (!GetOwner()->HasAuthority())
	{
		return;
	}

	if (UDkInventoryItem* AvailableStackItem{ GetAvailableStackForShopItem(NewShopItem) })
	{
		AvailableStackItem->IncrementStackCount();
		OnInventoryItemStackCountChanged.Broadcast(AvailableStackItem->GetHandle(), AvailableStackItem->GetStackCount());
		ClientInventoryItemStackCountChanged(AvailableStackItem->GetHandle(), AvailableStackItem->GetStackCount());
	}
	else
	{
		UDkInventoryItem* NewInventoryItem{ NewObject<UDkInventoryItem>() };
		FDkInventoryItemHandle NewInventoryItemHandle{ FDkInventoryItemHandle::CreateNewHandle() };
		NewInventoryItem->InitializeItem(NewInventoryItemHandle, NewShopItem);
		InventoryMap.Add(NewInventoryItemHandle, NewInventoryItem);
		OnInventoryItemAdded.Broadcast(NewInventoryItem);

		UE_LOG(LogTemp, Warning, TEXT("Server granted new inventory item: %s with handle ID: %d"),
			*(NewInventoryItem->GetShopItem()->GetShopItemName().ToString()),
			NewInventoryItemHandle.GetHandleId());

		ClientInventoryItemAdded(NewInventoryItemHandle, NewShopItem);

		NewInventoryItem->ApplyGASModifications(OwnerAbilitySystemComponent);
		CheckInventoryItemCombination(NewInventoryItem);
	}
}

void UDkInventoryComponent::ServerActivateInventoryItem_Implementation(FDkInventoryItemHandle ItemHandle)
{
	UDkInventoryItem* InventoryItem{ GetInventoryItemByHandle(ItemHandle) };
	if (!InventoryItem)
	{
		return;
	}

	InventoryItem->TryActivateGrantedAbility(OwnerAbilitySystemComponent);

	const UDkPrimaryDA_ShopItem* ShopItem{ InventoryItem->GetShopItem() };
	if (ShopItem->IsConsumable())
	{
		ServerConsumeInventoryItem(InventoryItem);
	}
}

bool UDkInventoryComponent::ServerActivateInventoryItem_Validate(FDkInventoryItemHandle ItemHandle)
{
	return true;
}

void UDkInventoryComponent::ServerSellInventoryItem_Implementation(FDkInventoryItemHandle ItemHandle)
{
	UDkInventoryItem* InventoryItem{ GetInventoryItemByHandle(ItemHandle) };
	if (!InventoryItem || !InventoryItem->IsValid()) 
	{
		return;
	}

	float ItemSellPrice{ InventoryItem->GetShopItem()->GetShopItemSellPrice() };
	
	OwnerAbilitySystemComponent->ApplyModToAttribute(
		UDkPlayerAttributeSet::GetGoldAttribute(), EGameplayModOp::Additive, ItemSellPrice * InventoryItem->GetStackCount()
	); // Sell all stacks of the item for their total sell price

	ServerRemoveInventoryItem(InventoryItem);
}

bool UDkInventoryComponent::ServerSellInventoryItem_Validate(FDkInventoryItemHandle ItemHandle)
{
	return true;
}

void UDkInventoryComponent::ServerConsumeInventoryItem(UDkInventoryItem* InventoryItem)
{
	if (!GetOwner()->HasAuthority() || !InventoryItem)
	{
		return;
	}

	InventoryItem->ApplyConsumeEffects(OwnerAbilitySystemComponent);

	if (!InventoryItem->DecrementStackCount())
	{
		ServerRemoveInventoryItem(InventoryItem);
	}
	else
	{
		OnInventoryItemStackCountChanged.Broadcast(InventoryItem->GetHandle(), InventoryItem->GetStackCount());
		ClientInventoryItemStackCountChanged(InventoryItem->GetHandle(), InventoryItem->GetStackCount());
	}
}

void UDkInventoryComponent::ServerRemoveInventoryItem(UDkInventoryItem* InventoryItem)
{
	if (!GetOwner()->HasAuthority() || !InventoryItem)
	{
		return;
	}

	InventoryItem->RemoveGASModifications(OwnerAbilitySystemComponent);
	OnInventoryItemRemoved.Broadcast(InventoryItem->GetHandle());
	InventoryMap.Remove(InventoryItem->GetHandle());
	ClientInventoryItemRemoved(InventoryItem->GetHandle());
}

void UDkInventoryComponent::CheckInventoryItemCombination(UDkInventoryItem* InventoryItem)
{
	if (!GetOwner()->HasAuthority() || !InventoryItem)
	{
		return;
	}

	const FDkShopItemCollection* CombinationItems{ 
		UDkAssetManager::Get().GetCombinationsForShopItem(InventoryItem->GetShopItem()) 
	};
	if (!CombinationItems)
	{
		return;
	}

	for (const UDkPrimaryDA_ShopItem* CombinationItem : CombinationItems->GetShopItems())
	{
		TArray<UDkInventoryItem*> FoundIngredientItems;
		if (!FoundIngredientForItem(CombinationItem, FoundIngredientItems))
		{
			continue;
		}

		for (UDkInventoryItem* IngredientItem : FoundIngredientItems)
		{
			ServerRemoveInventoryItem(IngredientItem);
		}

		ServerGrantShopItemToOwner(CombinationItem);
		return; // Only allow one combination to be processed at a time, so we break after the first successful combination
	}
}

void UDkInventoryComponent::ClientInventoryItemRemoved_Implementation(FDkInventoryItemHandle AssignedItemHandle)
{
	if (GetOwner()->HasAuthority())
	{
		return;
	}

	UDkInventoryItem* RemovedItem{ GetInventoryItemByHandle(AssignedItemHandle) };
	if (!RemovedItem)
	{
		return;
	}

	OnInventoryItemRemoved.Broadcast(AssignedItemHandle);
	InventoryMap.Remove(AssignedItemHandle);
}

void UDkInventoryComponent::ClientInventoryItemStackCountChanged_Implementation(FDkInventoryItemHandle Handle, int NewStackCount)
{
	if (GetOwner()->HasAuthority())
	{
		return;
	}

	UDkInventoryItem* FoundInventoryItem{ GetInventoryItemByHandle(Handle) };
	if (FoundInventoryItem)
	{
		FoundInventoryItem->SetStackCount(NewStackCount);
		OnInventoryItemStackCountChanged.Broadcast(Handle, NewStackCount);
		UE_LOG(LogTemp, Warning, TEXT("Client updated stack count for inventory item with handle ID: %d to new stack count: %d"),
			Handle.GetHandleId(), NewStackCount);
	}
}

void UDkInventoryComponent::ServerPurchaseShopItem_Implementation(const UDkPrimaryDA_ShopItem* ShopItemToPurchase)
{
	if (!ShopItemToPurchase
		|| GetGoldAmount() < ShopItemToPurchase->GetShopItemPrice()
		|| IsInventoryFullForShopItem(ShopItemToPurchase))
	{
		return;
	}

	OwnerAbilitySystemComponent->ApplyModToAttribute(
		UDkPlayerAttributeSet::GetGoldAttribute(), EGameplayModOp::Additive, -ShopItemToPurchase->GetShopItemPrice()
	); // Subtract the gold cost of the item

	UE_LOG(LogTemp, Warning, TEXT("Server processed purchase of shop item: %s for price: %f"), 
		*(ShopItemToPurchase->GetShopItemName().ToString()), ShopItemToPurchase->GetShopItemPrice());

	ServerGrantShopItemToOwner(ShopItemToPurchase);
}

bool UDkInventoryComponent::ServerPurchaseShopItem_Validate(const UDkPrimaryDA_ShopItem* ShopItem)
{
	return true;
}

void UDkInventoryComponent::ClientInventoryItemAdded_Implementation(FDkInventoryItemHandle Handle, const UDkPrimaryDA_ShopItem* ShopItem)
{
	if (GetOwner()->HasAuthority())
	{
		return;
	}

	UDkInventoryItem* NewInventoryItem{ NewObject<UDkInventoryItem>() };
	NewInventoryItem->InitializeItem(Handle, ShopItem);
	InventoryMap.Add(Handle, NewInventoryItem);
	OnInventoryItemAdded.Broadcast(NewInventoryItem);

	UE_LOG(LogTemp, Warning, TEXT("Client received new inventory item: %s with handle ID: %d"), 
		*(NewInventoryItem->GetShopItem()->GetShopItemName().ToString())
		, Handle.GetHandleId());
}