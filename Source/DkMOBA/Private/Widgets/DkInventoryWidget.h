#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/DkInventoryItem.h"

#include "DkInventoryWidget.generated.h"

class UDkInventoryComponent;
class UDkInventoryItemWidget;
class UWrapBox;

/**
 * 
 */
UCLASS()
class UDkInventoryWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** @brief Called when the widget is constructed */
	virtual void NativeConstruct() override;

private:

	/** @brief The wrap box that contains the inventory item widgets. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> ItemList;

	/** @brief The class of the inventory item widget to create for each inventory item. */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UDkInventoryItemWidget> InventoryItemWidgetClass;

	/** @brief The inventory component that this widget is displaying. */
	UPROPERTY()
	TObjectPtr<UDkInventoryComponent> InventoryComponent;

	/** @brief The inventory item widgets that are currently displayed in the inventory. */
	TArray<TObjectPtr<UDkInventoryItemWidget>> InventoryItemWidgets;

	/** @brief A map of inventory item handles to their corresponding inventory item widgets. */
	TMap<FDkInventoryItemHandle, UDkInventoryItemWidget*> PopulatedItemEntryWidgets;

	/** @brief Callback function for when an inventory item is added from the inventory. */
	void OnInventoryItemAdded(const UDkInventoryItem* NewInventoryItem);

	/** @brief Callback function for when the stack count of an inventory item changes. */
	void OnInventoryItemStackCountChanged(const FDkInventoryItemHandle& Handle, int NewStackCount);

	/** @brief Retrieves the next available slot in the inventory item list. */
	UDkInventoryItemWidget* GetNextAvailableSlot();

	/** @brief Handles the drag and drop operation when an inventory item is dropped onto another inventory item widget. */
	void HandleItemDragDropOperation(UDkInventoryItemWidget* DestinationWidget, UDkInventoryItemWidget* SourceWidget);

};
