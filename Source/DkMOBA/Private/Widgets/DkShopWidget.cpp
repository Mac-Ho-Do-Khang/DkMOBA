#include "Widgets/DkShopWidget.h"
#include "Components/TileView.h"
#include "Framework/DkAssetManager.h"
#include "Inventory/DkInventoryComponent.h"
#include "Widgets/DkHighlightBorderStyle.h"
#include "Widgets/DkShopItemWidget.h"
#include "Widgets/DkItemTreeWidget.h"

void UDkShopWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	SetIsFocusable(true);
	SetVisibility(ESlateVisibility::HitTestInvisible);
	LoadShopItems();
	ShopItemList->OnEntryWidgetGenerated().AddUObject(this, &UDkShopWidget::OnShopItemWidgetGenerated);

	if (APawn* OwnerPawn{ GetOwningPlayerPawn() })
	{
		OwnerInventoryComponent = OwnerPawn->GetComponentByClass<UDkInventoryComponent>();
	}
}

void UDkShopWidget::LoadShopItems()
{
	UDkAssetManager::Get().LoadShopItems(FStreamableDelegate::CreateUObject(this, &UDkShopWidget::OnShopItemsLoadFinished));
}

void UDkShopWidget::OnShopItemsLoadFinished()
{
	TArray<const UDkPrimaryDA_ShopItem*> LoadedShopItems;
	UDkAssetManager::Get().GetLoadedShopItems(LoadedShopItems);
	for (const UDkPrimaryDA_ShopItem* LoadedShopItem : LoadedShopItems)
	{
		ShopItemList->AddItem(const_cast<UDkPrimaryDA_ShopItem*>(LoadedShopItem));
	}
}

void UDkShopWidget::OnShopItemWidgetGenerated(UUserWidget& GeneratedWidget)
{
	if (UDkShopItemWidget * ShopItemWidget{ Cast<UDkShopItemWidget>(&GeneratedWidget) })
	{
		if (OwnerInventoryComponent)
		{
			ShopItemWidget->OnShopItemPurchaseIssued.AddUObject(OwnerInventoryComponent, &UDkInventoryComponent::TryPurchaseShopItem);
		}

		ShopItemWidget->OnShopItemClicked.AddUObject(this, &UDkShopWidget::ShowShopItemCombinationTree);

		ShopItemToWidgetMap.Add(ShopItemWidget->GetShopItem(), ShopItemWidget);

		// A recycled entry may be generated for the already-selected item, so restore its highlight.
		if (ShopItemCombinationTree)
		{
			ShopItemWidget->SetHighlighted(
				ShopItemCombinationTree->IsCenterNodeHighlightEnabled() && ShopItemWidget->GetShopItem() == SelectedShopItem,
				ShopItemCombinationTree->GetCenterNodeHighlightStyle()
			);
		}
	}
}

void UDkShopWidget::ShowShopItemCombinationTree(const UDkShopItemWidget* SelectedShopItemWidget)
{
	if (ShopItemCombinationTree)
	{
		ShopItemCombinationTree->DrawTreeFromNode(SelectedShopItemWidget);
	}

	SelectedShopItem = SelectedShopItemWidget ? SelectedShopItemWidget->GetShopItem() : nullptr;
	RefreshSelectedItemHighlight();
}

void UDkShopWidget::RefreshSelectedItemHighlight()
{
	if (!ShopItemCombinationTree)
	{
		return;
	}

	// Reuse the tree's center-node highlight style so the selected shop item is framed identically.
	const bool bHighlightEnabled{ ShopItemCombinationTree->IsCenterNodeHighlightEnabled() };
	const FDkHighlightBorderStyle& HighlightStyle{ ShopItemCombinationTree->GetCenterNodeHighlightStyle() };

	for (const TPair<const UDkPrimaryDA_ShopItem*, UDkShopItemWidget*>& ShopItemEntry : ShopItemToWidgetMap)
	{
		if (UDkShopItemWidget* ShopItemWidget{ ShopItemEntry.Value })
		{
			ShopItemWidget->SetHighlighted(bHighlightEnabled && ShopItemEntry.Key == SelectedShopItem, HighlightStyle);
		}
	}
}
