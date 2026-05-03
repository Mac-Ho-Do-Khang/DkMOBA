#include "Widgets/DkInventoryWidget.h"
#include "Blueprint/SlateBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Inventory/DkInventoryComponent.h"
#include "Widgets/DkInventoryContextMenuWidget.h"
#include "Widgets/DkInventoryItemWidget.h"

void UDkInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (APawn* OwningPawn{ GetOwningPlayerPawn() })
	{
		InventoryComponent = OwningPawn->GetComponentByClass<UDkInventoryComponent>();
		if (InventoryComponent)
		{
			InventoryComponent->OnInventoryItemAdded.AddUObject(
				this, &UDkInventoryWidget::OnInventoryItemAdded
			);
			InventoryComponent->OnInventoryItemRemoved.AddUObject(
				this, &UDkInventoryWidget::OnInventoryItemRemoved
			);
			InventoryComponent->OnInventoryItemStackCountChanged.AddUObject(
				this, &UDkInventoryWidget::OnInventoryItemStackCountChanged
			);
			InventoryComponent->OnInventoryItemAbilityCommited.AddUObject(
				this, &UDkInventoryWidget::OnInventoryItemAbilityCommited
			);

			int InventoryCapacity{ InventoryComponent->GetCapacity() };
			ItemList->ClearChildren();

			for (int i{};i<InventoryCapacity;++i)
			{
				UDkInventoryItemWidget* NewEmptyWidget{ 
					CreateWidget<UDkInventoryItemWidget>(GetOwningPlayer(), InventoryItemWidgetClass) 
				};

				if (NewEmptyWidget)
				{
					NewEmptyWidget->SetInventoryItemSlotNumber(i);
					UWrapBoxSlot* NewItemSlot{ ItemList->AddChildToWrapBox(NewEmptyWidget) };
					NewItemSlot->SetPadding(FMargin{ 2.f });
					InventoryItemWidgets.Add(NewEmptyWidget);

					NewEmptyWidget->OnInventoryItemDropped.AddUObject(this, &UDkInventoryWidget::HandleItemDragDropOperation);
					NewEmptyWidget->OnLeftButtonClicked.AddUObject(InventoryComponent, &UDkInventoryComponent::TryActivateInventoryItem);
					NewEmptyWidget->OnRightButtonClicked.AddUObject(this, &UDkInventoryWidget::ToggleContextMenuWidgetVisibility);
				}
			}

			SpawnContextMenuWidget();
		}
	}
}

void UDkInventoryWidget::NativeOnFocusChanging(
	const FWeakWidgetPath& PreviousFocusPath, 
	const FWidgetPath&     NewWidgetPath, 
	const FFocusEvent&     InFocusEvent)
{
	Super::NativeOnFocusChanging(PreviousFocusPath, NewWidgetPath, InFocusEvent);
	
	if (!NewWidgetPath.ContainsWidget(InventoryContextMenuWidget->GetCachedWidget().Get()))
	{
		ClearContextMenuWidget();
	}
}

void UDkInventoryWidget::SpawnContextMenuWidget()
{
	if (!InventoryContextMenuWidgetClass)
	{
		return;
	}

	InventoryContextMenuWidget = CreateWidget<UDkInventoryContextMenuWidget>(this, InventoryContextMenuWidgetClass);
	if (InventoryContextMenuWidget)
	{
		InventoryContextMenuWidget->GetSellButtonClickedEvent().AddDynamic(this, &UDkInventoryWidget::SellFocusedItem);
		InventoryContextMenuWidget->GetUseButtonClickedEvent().AddDynamic(this, &UDkInventoryWidget::UseFocusedItem);
		InventoryContextMenuWidget->AddToViewport(1); // Place on top of the inventory widget
		SetContextMenuWidgetVisibility(false);
	}
}

void UDkInventoryWidget::OnInventoryItemAdded(const UDkInventoryItem* NewInventoryItem)
{
	if (!NewInventoryItem)
	{
		return;
	}

	if (UDkInventoryItemWidget* NextAvailableSlot{ GetNextAvailableSlot() })
	{
		NextAvailableSlot->UpdateInventoryItem(NewInventoryItem);
		PopulatedItemEntryWidgets.Add(NewInventoryItem->GetHandle(), NextAvailableSlot);

		if (InventoryComponent)
		{
			InventoryComponent->ItemSlotChanged(NewInventoryItem->GetHandle(), NextAvailableSlot->GetInventoryItemSlotNumber());
		}
	}
}

void UDkInventoryWidget::OnInventoryItemRemoved(const FDkInventoryItemHandle& AssignedItemHandle)
{
	if (UDkInventoryItemWidget** FoundWidgetPtrPtr{ PopulatedItemEntryWidgets.Find(AssignedItemHandle) })
	{
		if (*FoundWidgetPtrPtr)
		{
			(*FoundWidgetPtrPtr)->UpdateInventoryItem(nullptr);
			PopulatedItemEntryWidgets.Remove(AssignedItemHandle);
		}
	}
}

void UDkInventoryWidget::OnInventoryItemStackCountChanged(const FDkInventoryItemHandle& Handle, int NewStackCount)
{
	if (UDkInventoryItemWidget** FoundWidgetPtrPtr{ PopulatedItemEntryWidgets.Find(Handle) })
	{
		(*FoundWidgetPtrPtr)->UpdateStackCount();
	}
}

void UDkInventoryWidget::OnInventoryItemAbilityCommited(
	const FDkInventoryItemHandle& ItemHandle, 
	float						  CooldownDuration, 
	float						  CooldownRemaining)
{
	UDkInventoryItemWidget** FoundWidgetPtrPtr{ PopulatedItemEntryWidgets.Find(ItemHandle) };
	if (FoundWidgetPtrPtr && *FoundWidgetPtrPtr)
	{
		(*FoundWidgetPtrPtr)->StartCooldown(CooldownDuration, CooldownRemaining);
	}
}

UDkInventoryItemWidget* UDkInventoryWidget::GetNextAvailableSlot()
{
	for (UDkInventoryItemWidget* InventoryItemWidget : InventoryItemWidgets)
	{
		if (InventoryItemWidget->IsEmpty())
		{
			return InventoryItemWidget;
		}
	}

	return nullptr;
}

void UDkInventoryWidget::HandleItemDragDropOperation(UDkInventoryItemWidget* DestinationWidget, UDkInventoryItemWidget* SourceWidget)
{
	const UDkInventoryItem* SourceItem{ SourceWidget->GetInventoryItem() };
	const UDkInventoryItem* DestinationItem{ DestinationWidget->GetInventoryItem() };

	DestinationWidget->UpdateInventoryItem(SourceItem);
	SourceWidget->UpdateInventoryItem(DestinationItem);

	PopulatedItemEntryWidgets[DestinationWidget->GetInventoryItemHandle()] = DestinationWidget;
	if (InventoryComponent)
	{
		InventoryComponent->ItemSlotChanged(DestinationWidget->GetInventoryItemHandle(), DestinationWidget->GetInventoryItemSlotNumber());
	}

	if (!SourceWidget->IsEmpty())
	{
		PopulatedItemEntryWidgets[SourceWidget->GetInventoryItemHandle()] = SourceWidget;
		if (InventoryComponent)
		{
			InventoryComponent->ItemSlotChanged(SourceWidget->GetInventoryItemHandle(), SourceWidget->GetInventoryItemSlotNumber());
		}
	}
}

void UDkInventoryWidget::SellFocusedItem()
{
	InventoryComponent->SellInventoryItem(FocusedItemHandle);
	SetContextMenuWidgetVisibility(false);
}

void UDkInventoryWidget::UseFocusedItem()
{
	InventoryComponent->TryActivateInventoryItem(FocusedItemHandle);
	SetContextMenuWidgetVisibility(false);
}

void UDkInventoryWidget::SetContextMenuWidgetVisibility(bool bIsVisible)
{
	if (InventoryContextMenuWidget)
	{
		InventoryContextMenuWidget->SetVisibility(bIsVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UDkInventoryWidget::ToggleContextMenuWidgetVisibility(const FDkInventoryItemHandle& SelectedItemHandle)
{
	if (FocusedItemHandle == SelectedItemHandle)
	{
		ClearContextMenuWidget();
		return;
	}

	FocusedItemHandle = SelectedItemHandle;

	UDkInventoryItemWidget** FoundWidgetPtrPtr{ PopulatedItemEntryWidgets.Find(SelectedItemHandle) };
	if (!FoundWidgetPtrPtr)
	{
		return;
	}

	UDkInventoryItemWidget* FoundWidgetPtr{ *FoundWidgetPtrPtr };
	if (!FoundWidgetPtr)
	{
		return;
	}

	SetContextMenuWidgetVisibility(true);

	FVector2D SelectedItemAbsolutePosition{ 
		FoundWidgetPtr->GetCachedGeometry().GetAbsolutePositionAtCoordinates(FVector2D{ 1.f, 0.5f }) 
	};
	FVector2D ItemWidgetPixelPosition, ItemWidgetViewportPosition;
	USlateBlueprintLibrary::AbsoluteToViewport(
		this, SelectedItemAbsolutePosition, ItemWidgetPixelPosition, ItemWidgetViewportPosition
	);

	APlayerController* OwningPlayerController{ GetOwningPlayer() };
	if (OwningPlayerController)
	{
		int ViewportSizeX, ViewportSizeY;
		OwningPlayerController->GetViewportSize(ViewportSizeX, ViewportSizeY);
		float Scale{ UWidgetLayoutLibrary::GetViewportScale(this) };
		double Overshoot{ ItemWidgetPixelPosition.Y + InventoryContextMenuWidget->GetDesiredSize().Y * Scale - ViewportSizeY };
		if (Overshoot > 0)
		{
			ItemWidgetPixelPosition.Y -= Overshoot;
		}
	}

	InventoryContextMenuWidget->SetPositionInViewport(ItemWidgetPixelPosition);
}

void UDkInventoryWidget::ClearContextMenuWidget()
{
	InventoryContextMenuWidget->SetVisibility(ESlateVisibility::Hidden);
	FocusedItemHandle = FDkInventoryItemHandle::InvalidHandle();
}
