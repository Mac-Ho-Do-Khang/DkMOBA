#include "Widgets/DkItemTooltipWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

void UDkItemTooltipWidget::SetItem(const UDkPrimaryDA_ShopItem* ShopItem)
{
	ItemNameText->SetText(ShopItem->GetShopItemName());
	ItemDescriptionText->SetText(ShopItem->GetShopItemDescription());
	ItemPriceText->SetText(FText::AsNumber((int)ShopItem->GetShopItemPrice()));
	ItemIconImage->SetBrushFromTexture(ShopItem->GetShopItemIcon());
}

void UDkItemTooltipWidget::SetPrice(float Price)
{
	ItemPriceText->SetText(FText::AsNumber((int)Price));
}
