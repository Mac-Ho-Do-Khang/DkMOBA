#include "Widgets/DkShopItemWidget.h"
#include "Components/ListView.h"
#include "Framework/DkAssetManager.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"
#include "Widgets/DkHighlightBorderStyle.h"

void UDkShopItemWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	InitializeWithShopItem(Cast<UDkPrimaryDA_ShopItem>(ListItemObject));
	ParentListView = Cast<UListView>(IUserObjectListEntry::GetOwningListView());

	// Reset highlight on (re)bind so a recycled entry doesn't inherit the previous item's state;
	// the shop re-applies the highlight for the selected item after generation.
	bIsHighlighted = false;
}

void UDkShopItemWidget::SetHighlighted(bool bInHighlighted, const FDkHighlightBorderStyle& Style)
{
	bIsHighlighted = bInHighlighted;

	if (bIsHighlighted)
	{
		HighlightBrush = Style.MakeBrush();
		HighlightPadding = Style.Padding;
	}

	Invalidate(EInvalidateWidgetReason::Paint);
}

int32 UDkShopItemWidget::NativePaint(
	const FPaintArgs&        Args,
	const FGeometry&         AllottedGeometry,
	const FSlateRect&        MyCullingRect,
	FSlateWindowElementList& OutDrawElements,
	int32                    LayerId,
	const FWidgetStyle&      InWidgetStyle,
	bool                     bParentEnabled) const
{
	int32 ResultLayerId{
		Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled)
	};

	if (bIsHighlighted)
	{
		// Draw the outline inset from the widget's edges so it stays inside the list cell (no clipping).
		const FVector2D LocalOffset{ HighlightPadding.Left, HighlightPadding.Top };
		const FVector2D OutlineSize{
			AllottedGeometry.GetLocalSize() - FVector2D{ HighlightPadding.Left + HighlightPadding.Right, HighlightPadding.Top + HighlightPadding.Bottom }
		};

		// Tint the draw with the brush's own (transparent) fill color so the box stays hollow and only
		// the rounded outline shows - passing an opaque tint here would fill the whole item instead.
		FSlateDrawElement::MakeBox(
			OutDrawElements,
			++ResultLayerId,
			AllottedGeometry.ToPaintGeometry(OutlineSize, FSlateLayoutTransform{ LocalOffset }),
			&HighlightBrush,
			ESlateDrawEffect::None,
			HighlightBrush.TintColor.GetSpecifiedColor() * InWidgetStyle.GetColorAndOpacityTint()
		);
	}

	return ResultLayerId;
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
