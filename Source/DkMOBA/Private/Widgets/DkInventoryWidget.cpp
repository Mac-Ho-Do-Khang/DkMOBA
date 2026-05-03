#include "Widgets/DkInventoryWidget.h"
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
	if (UDkInventoryItemWidget** FoundWidgetPtr{ PopulatedItemEntryWidgets.Find(AssignedItemHandle) })
	{
		if (*FoundWidgetPtr)
		{
			(*FoundWidgetPtr)->UpdateInventoryItem(nullptr);
			PopulatedItemEntryWidgets.Remove(AssignedItemHandle);
		}
	}
}

void UDkInventoryWidget::OnInventoryItemStackCountChanged(const FDkInventoryItemHandle& Handle, int NewStackCount)
{
	if (UDkInventoryItemWidget** FoundWidgetPtr{ PopulatedItemEntryWidgets.Find(Handle) })
	{
		(*FoundWidgetPtr)->UpdateStackCount();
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
	UE_LOG(LogTemp, Warning, TEXT("SellFocusedItem called"));
}

void UDkInventoryWidget::UseFocusedItem()
{
	UE_LOG(LogTemp, Warning, TEXT("UseFocusedItem called"));
}

void UDkInventoryWidget::SetContextMenuWidgetVisibility(bool bIsVisible)
{
	if (InventoryContextMenuWidget)
	{
		InventoryContextMenuWidget->SetVisibility(bIsVisible ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UDkInventoryWidget::ToggleContextMenuWidgetVisibility(const FDkInventoryItemHandle& FocusedItemHandle)
{
	UE_LOG(LogTemp, Warning, TEXT("ToggleContextMenuWidgetVisibility called"));
}
