#include "Widgets/DkShopItemWidget.h"
#include "Components/ListView.h"
#include "Framework/DkAssetManager.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"

void UDkShopItemWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	InitializeWithShopItem(Cast<UDkPrimaryDA_ShopItem>(ListItemObject));
	ParentListView = Cast<UListView>(IUserObjectListEntry::GetOwningListView());
}

void UDkShopItemWidget::OnRightMouseButtonClicked()
{
	OnShopItemPurchaseIssued.Broadcast(ShopItem);
}

void UDkShopItemWidget::OnLeftMouseButtonClicked()
{
	OnShopItemClicked.Broadcast(this);
}

void UDkShopItemWidget::CopyShopItemWidget(const UDkShopItemWidget* SourceWidget)
{
	OnShopItemPurchaseIssued = SourceWidget->OnShopItemPurchaseIssued;
	OnShopItemClicked = SourceWidget->OnShopItemClicked;
	ParentListView = SourceWidget->ParentListView;

	InitializeWithShopItem(SourceWidget->GetShopItem());
}

void UDkShopItemWidget::InitializeWithShopItem(const UDkPrimaryDA_ShopItem* NewShopItem)
{
	ShopItem = Cast<UDkPrimaryDA_ShopItem>(NewShopItem);

	if (!ShopItem)
	{
		return;
	}

	SetItemIcon(ShopItem->GetShopItemIcon());
	SetTooltipWidget(ShopItem);
}

TArray<const IDkTreeNodeInterface*> UDkShopItemWidget::ConvertShopItemsToInterfaces(const TArray<const UDkPrimaryDA_ShopItem*>& ShopItems) const
{
	TArray<const IDkTreeNodeInterface*> Interfaces;
	
	if (!ParentListView)
	{
		return Interfaces;
	}

	for (const UDkPrimaryDA_ShopItem* Item : ShopItems)
	{
		const UDkShopItemWidget* ShopItemWidget{ ParentListView->GetEntryWidgetFromItem<UDkShopItemWidget>(Item) };
		if (ShopItemWidget)
		{
			Interfaces.Add(ShopItemWidget);
		}
	}

	return Interfaces;
}

UUserWidget* UDkShopItemWidget::GetWidget() const
{
	UDkShopItemWidget* Copy{ CreateWidget<UDkShopItemWidget>(GetOwningPlayer(), GetClass())};
	Copy->CopyShopItemWidget(this);
	return Copy;
}

TArray<const IDkTreeNodeInterface*> UDkShopItemWidget::GetInputs() const
{
	const FDkShopItemCollection* Collection{ UDkAssetManager::Get().GetCombinationsForShopItem(ShopItem) };
	if (Collection)
	{
		return ConvertShopItemsToInterfaces(Collection->GetShopItems());
	}

	return TArray<const IDkTreeNodeInterface*>{};
}

TArray<const IDkTreeNodeInterface*> UDkShopItemWidget::GetOutputs() const
{
	const FDkShopItemCollection* Collection{ UDkAssetManager::Get().GetIngredientsForShopItem(ShopItem) };
	if (Collection)
	{
		return ConvertShopItemsToInterfaces(Collection->GetShopItems());
	}

	return TArray<const IDkTreeNodeInterface*>();
}

const UObject* UDkShopItemWidget::GetItemObject() const
{
	return ShopItem;
}
