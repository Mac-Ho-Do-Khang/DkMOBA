#include "Widgets/DkItemWidget.h"
#include "Components/Image.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"
#include "Widgets/DkItemTooltipWidget.h"

void UDkItemWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetIsFocusable(true);
}

FReply UDkItemWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply SuperReply{ Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent) };

	if (InMouseEvent.IsMouseButtonDown(EKeys::RightMouseButton))
	{
		// Swap the keyboard focus into this widget
		return FReply::Handled().SetUserFocus(TakeWidget()); 
	}

	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		// Swap the keyboard focus into this widget and detect a drag operation
		return FReply::Handled().SetUserFocus(TakeWidget()).DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}

	return SuperReply;
}

FReply UDkItemWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FReply SuperReply{ Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent) };

	if (HasAnyUserFocus())
	{
		if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
		{
			OnRightMouseButtonClicked();
			return FReply::Handled();
		}

		if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
		{
			OnLeftMouseButtonClicked();
			return FReply::Handled();
		}
	}

	return SuperReply;
}

void UDkItemWidget::OnRightMouseButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("Right mouse button clicked on item widget!"));
}

void UDkItemWidget::OnLeftMouseButtonClicked()
{
	UE_LOG(LogTemp, Warning, TEXT("Left mouse button clicked on item widget!"));
}

void UDkItemWidget::SetItemIcon(UTexture2D* NewIcon)
{
	ItemIcon->SetBrushFromTexture(NewIcon);
}

UDkItemTooltipWidget* UDkItemWidget::SetTooltipWidget(const UDkPrimaryDA_ShopItem* ShopItem)
{
	if (!ShopItem)
	{
		return nullptr;
	}

	if (GetOwningPlayer() && ItemTooltipWidgetClass)
	{
		UDkItemTooltipWidget* TooltipWidget{ CreateWidget<UDkItemTooltipWidget>(GetOwningPlayer(), ItemTooltipWidgetClass) };
		if (TooltipWidget)
		{
			TooltipWidget->SetItem(ShopItem);
			SetToolTip(TooltipWidget);
		}

		return TooltipWidget;
	}

	return nullptr;
}

UImage* UDkItemWidget::GetItemIcon()
{
	return ItemIcon;
}
