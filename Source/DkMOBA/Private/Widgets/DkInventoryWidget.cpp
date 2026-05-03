#include "Widgets/DkInventoryWidget.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Inventory/DkInventoryComponent.h"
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
				}
			}
		}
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
