#include "Inventory/DkPrimaryDA_ShopItem.h"

FPrimaryAssetId UDkPrimaryDA_ShopItem::GetPrimaryAssetId() const
{
	return FPrimaryAssetId{ GetShopItemAssetType(), GetFName() };
}

FPrimaryAssetType UDkPrimaryDA_ShopItem::GetShopItemAssetType()
{
	return FPrimaryAssetType{ "ShopItem" };
}

UTexture2D* UDkPrimaryDA_ShopItem::GetShopItemIcon() const
{
	return ShopItemIcon.LoadSynchronous();
}

FDkShopItemCollection::FDkShopItemCollection()
	: ShopItems{}
{
}

FDkShopItemCollection::FDkShopItemCollection(const TArray<const UDkPrimaryDA_ShopItem*>& InShopItems)
	: ShopItems{ InShopItems }
{
}

TArray<const UDkPrimaryDA_ShopItem*> FDkShopItemCollection::GetShopItems() const
{
	return ShopItems;
}

void FDkShopItemCollection::AddShopItem(const UDkPrimaryDA_ShopItem* ShopItem, bool bAllowDuplicates)
{
	if (!bAllowDuplicates && ContainsShopItem(ShopItem))
	{
		return;
	}

	ShopItems.Add(ShopItem);
}

bool FDkShopItemCollection::ContainsShopItem(const UDkPrimaryDA_ShopItem* ShopItem) const
{
	return ShopItems.Contains(ShopItem);
}
