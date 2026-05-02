#include "Inventory/DkInventoryComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkPlayerAttributeSet.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

UDkInventoryComponent::UDkInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDkInventoryComponent::TryPurchaseShopItem(const UDkPrimaryDA_ShopItem* ShopItem)
{
	if (!OwnerAbilitySystemComponent)
	{
		return;
	}

	ServerPurchaseShopItem(ShopItem);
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

void UDkInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwner());
}

void UDkInventoryComponent::ServerPurchaseShopItem_Implementation(const UDkPrimaryDA_ShopItem* ShopItem)
{
	if (!ShopItem)
	{
		return;
	}	
	
	if (GetGoldAmount() < ShopItem->GetShopItemPrice())
	{
		return;
	}

	OwnerAbilitySystemComponent->ApplyModToAttribute(
		UDkPlayerAttributeSet::GetGoldAttribute(), EGameplayModOp::Additive, -ShopItem->GetShopItemPrice()
	); // Subtract the gold cost of the item 
	UE_LOG(LogTemp, Warning, TEXT("Purchased shop item: %s for %f gold"), *ShopItem->GetShopItemName().ToString(), ShopItem->GetShopItemPrice());
}

bool UDkInventoryComponent::ServerPurchaseShopItem_Validate(const UDkPrimaryDA_ShopItem* ShopItem)
{
	return true;
}