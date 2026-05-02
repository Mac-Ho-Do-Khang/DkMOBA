#include "Widgets/DkShopItemWidget.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

void UDkShopItemWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	ShopItem = Cast<UDkPrimaryDA_ShopItem>(ListItemObject);
	
	if (!ShopItem)
	{
		return;
	}

	SetItemIcon(ShopItem->GetShopItemIcon());
	SetTooltipWidget(ShopItem);
}

void UDkShopItemWidget::OnRightMouseButtonClicked()
{
	OnShopItemPurchaseIssued.Broadcast(ShopItem);
}

void UDkShopItemWidget::OnLeftMouseButtonClicked()
{
	OnShopItemClicked.Broadcast(this);
}
