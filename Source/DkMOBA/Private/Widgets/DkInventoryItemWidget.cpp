#include "Widgets/DkInventoryItemWidget.h"
#include "Components/TextBlock.h"
#include "Inventory/DkInventoryItem.h"
#include "Inventory/DkPrimaryDA_ShopItem.h"
#include "Widgets/DkInventoryItemDragDropOperation.h"
#include "Widgets/DkItemTooltipWidget.h"

void UDkInventoryItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	EmptySlot();
}

void UDkInventoryItemWidget::UpdateInventoryItem(const UDkInventoryItem* NewInventoryItem)
{
	InventoryItem = NewInventoryItem;

	if (!InventoryItem || !InventoryItem->IsValid() || InventoryItem->GetStackCount() <= 0)
	{
		EmptySlot();
		return;
	}

	SetItemIcon(NewInventoryItem->GetShopItem()->GetShopItemIcon());
	UDkItemTooltipWidget* TooltipWidget{ SetTooltipWidget(InventoryItem->GetShopItem()) };
	if (TooltipWidget)
	{
		TooltipWidget->SetPrice(InventoryItem->GetShopItem()->GetShopItemSellPrice());
	}

	if (InventoryItem->GetShopItem()->IsStackable())
	{
		StackCountText->SetVisibility(ESlateVisibility::Visible);
		UpdateStackCount();
	}
	else
	{
		StackCountText->SetVisibility(ESlateVisibility::Hidden);
	}
}

bool UDkInventoryItemWidget::IsEmpty() const
{
	return !InventoryItem || !InventoryItem->IsValid();
}

void UDkInventoryItemWidget::EmptySlot()
{
	InventoryItem = nullptr;
	SetItemIcon(EmptyIconTexture);
	SetToolTip(nullptr);

	StackCountText->SetVisibility(ESlateVisibility::Hidden);
	CooldownCountText->SetVisibility(ESlateVisibility::Hidden);
	CooldownDurationText->SetVisibility(ESlateVisibility::Hidden);
	ManaCostText->SetVisibility(ESlateVisibility::Hidden);
}

void UDkInventoryItemWidget::UpdateStackCount()
{
	if (InventoryItem && InventoryItem->IsValid())
	{
		StackCountText->SetText(FText::AsNumber(InventoryItem->GetStackCount()));
	}
}

UTexture2D* UDkInventoryItemWidget::GetIconTexture() const
{
	if (InventoryItem && InventoryItem->GetShopItem())
	{
		return InventoryItem->GetShopItem()->GetShopItemIcon();
	}

	return nullptr;
}

const UDkInventoryItem* UDkInventoryItemWidget::GetInventoryItem()
{
	return InventoryItem;
}

FDkInventoryItemHandle UDkInventoryItemWidget::GetInventoryItemHandle() const
{
	if (!IsEmpty())
	{
		return InventoryItem->GetHandle();
	}

	return FDkInventoryItemHandle::InvalidHandle();
}

void UDkInventoryItemWidget::OnRightMouseButtonClicked()
{
	if (!IsEmpty())
	{
		OnRightButtonClicked.Broadcast(GetInventoryItemHandle());
	}
}

void UDkInventoryItemWidget::OnLeftMouseButtonClicked()
{
	if (!IsEmpty())
	{
		OnLeftButtonClicked.Broadcast(GetInventoryItemHandle());
	}
}

void UDkInventoryItemWidget::NativeOnDragDetected(
	const FGeometry&     InGeometry, 
	const FPointerEvent& InMouseEvent, 
	UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	if (!IsEmpty() && DragDropOperationClass)
	{
		UDkInventoryItemDragDropOperation* DragDropOperation{ 
			NewObject<UDkInventoryItemDragDropOperation>(this, DragDropOperationClass)
		};
		if (DragDropOperation)
		{
			DragDropOperation->SetDraggedItem(this);
			OutOperation = DragDropOperation;
		}
	}
}

bool UDkInventoryItemWidget::NativeOnDrop(
	const FGeometry&      InGeometry, 
	const FDragDropEvent& InDragDropEvent, 
	UDragDropOperation*   InOperation)
{
	if (UDkInventoryItemWidget * OtherWidget{ Cast<UDkInventoryItemWidget>(InOperation->Payload) })
	{
		if (!OtherWidget->IsEmpty())
		{
			OnInventoryItemDropped.Broadcast(this, OtherWidget);
		}
	}

	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

void UDkInventoryItemWidget::StartCooldown(float CooldownDuration, float CooldownRemaining)
{
	UE_LOG(LogTemp, Warning, TEXT("Starting cooldown for inventory item with handle ID: %d. Cooldown duration: %f, Cooldown remaining: %f"),
		GetInventoryItemHandle().GetHandleId(), CooldownDuration, CooldownRemaining);
}
