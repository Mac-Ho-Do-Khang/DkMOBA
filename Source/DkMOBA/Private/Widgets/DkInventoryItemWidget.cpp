#include "Widgets/DkInventoryItemWidget.h"
#include "Components/Image.h"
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
	UnbindCanCastAbilityDelegate();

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

	ClearCooldown();

	if (InventoryItem->IsGrantingAnyAbility())
	{
		UpdateCanAbilityCastDisplay(InventoryItem->CanCastGrantedAbility());

		float AbilityCooldownRemaining{ InventoryItem->GetAbilityCooldownRemaining() };
		float AbilityCooldownDuration{ InventoryItem->GetAbilityCooldownDuration() };

		if (AbilityCooldownRemaining > 0.f)
		{
			StartCooldown(AbilityCooldownDuration, AbilityCooldownRemaining);
		}

		float ManaCost{ InventoryItem->GetAbilityCooldownManaCost() };
		ManaCostText->SetVisibility(ManaCost == 0.f ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
		ManaCostText->SetText(FText::AsNumber(ManaCost));

		CooldownDurationText->SetVisibility(AbilityCooldownDuration == 0.f ? ESlateVisibility::Hidden : ESlateVisibility::Visible);
		CooldownDurationText->SetText(FText::AsNumber(AbilityCooldownDuration));

		BindCanCastAbilityDelegate();
	}
	else
	{
		ManaCostText->SetVisibility(ESlateVisibility::Hidden);
		CooldownDurationText->SetVisibility(ESlateVisibility::Hidden);
		CooldownCountText->SetVisibility(ESlateVisibility::Hidden);
		UpdateCanAbilityCastDisplay(true);
	}
}

bool UDkInventoryItemWidget::IsEmpty() const
{
	return !InventoryItem || !InventoryItem->IsValid();
}

void UDkInventoryItemWidget::EmptySlot()
{
	ClearCooldown();
	UnbindCanCastAbilityDelegate();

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

void UDkInventoryItemWidget::SetItemIcon(UTexture2D* NewIcon)
{
	if (GetItemIcon())
	{
		GetItemIcon()->GetDynamicMaterial()->SetTextureParameterValue(IconTextureParameterName, NewIcon);
		return;
	}

	Super::SetItemIcon(NewIcon);
}

void UDkInventoryItemWidget::UpdateCanAbilityCastDisplay(bool bCanCast)
{
	GetItemIcon()->GetDynamicMaterial()->SetScalarParameterValue(AbilityCastableMaterialParameterName, bCanCast ? 1.f : 0.f);
}

void UDkInventoryItemWidget::BindCanCastAbilityDelegate()
{
	if (InventoryItem)
	{
		const_cast<UDkInventoryItem*>(InventoryItem)->OnAbilityCanCastStateUpdated.AddUObject(
			this, &UDkInventoryItemWidget::UpdateCanAbilityCastDisplay
		);
	}
}

void UDkInventoryItemWidget::UnbindCanCastAbilityDelegate()
{
	if (InventoryItem)
	{
		const_cast<UDkInventoryItem*>(InventoryItem)->OnAbilityCanCastStateUpdated.RemoveAll(this);
	}
}

void UDkInventoryItemWidget::StartCooldown(float CooldownDuration, float CooldownRemaining)
{
	CooldownTimeRemaining = CooldownRemaining;
	CooldownTimeDuration = CooldownDuration;

	GetWorld()->GetTimerManager().SetTimer(
		CooldownTimerHandle, 
		this, 
		&UDkInventoryItemWidget::OnCooldownFinished,
		CooldownTimeRemaining
	);

	GetWorld()->GetTimerManager().SetTimer(
		CooldownUpdateTimerHandle, 
		this, 
		&UDkInventoryItemWidget::UpdateCooldown, 
		CooldownUpdateInterval, 
		true // Looping
	);

	CooldownCountText->SetVisibility(ESlateVisibility::Visible);
}

void UDkInventoryItemWidget::OnCooldownFinished()
{
	GetWorld()->GetTimerManager().ClearTimer(CooldownTimerHandle);
	// Also stop the looping updater; otherwise it keeps writing the cooldown sweep into this slot's
	// material after the cooldown is done or the slot is emptied (e.g. dragging a mid-cooldown item away).
	GetWorld()->GetTimerManager().ClearTimer(CooldownUpdateTimerHandle);
	CooldownCountText->SetVisibility(ESlateVisibility::Hidden);

	if (GetItemIcon())
	{
		GetItemIcon()->GetDynamicMaterial()->SetScalarParameterValue(CooldownAmountMaterialParameterName, 1.f);
	}
}

void UDkInventoryItemWidget::UpdateCooldown()
{
	CooldownTimeRemaining -= CooldownUpdateInterval;
	float CooldownPercent{ 1.f - CooldownTimeRemaining / CooldownTimeDuration };
	CooldownNumberFormatOptions.MaximumFractionalDigits = CooldownTimeRemaining > 1.f ? 0 : 1;
	CooldownCountText->SetText(FText::AsNumber(CooldownTimeRemaining, &CooldownNumberFormatOptions));

	if (GetItemIcon())
	{
		GetItemIcon()->GetDynamicMaterial()->SetScalarParameterValue(CooldownAmountMaterialParameterName, CooldownPercent);
	}
}

void UDkInventoryItemWidget::ClearCooldown()
{
	OnCooldownFinished();
}
