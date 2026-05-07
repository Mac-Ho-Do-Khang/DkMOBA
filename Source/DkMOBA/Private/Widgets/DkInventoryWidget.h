#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/DkInventoryItem.h"

#include "DkInventoryWidget.generated.h"

class UDkInventoryComponent;
class UDkInventoryContextMenuWidget;
class UDkInventoryItemWidget;
class UWrapBox;

/**
 * @brief Widget displaying the player's full inventory as a grid of `UDkInventoryItemWidget` slots.
 *
 * Responds to inventory component delegates to add, remove, or update slot widgets,
 * and manages a contextual popup menu for item interaction.
 */
UCLASS()
class UDkInventoryWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** @brief Called when the widget is constructed */
	virtual void NativeConstruct() override;

	virtual void NativeOnFocusChanging(
		const FWeakWidgetPath& PreviousFocusPath, 
		const FWidgetPath&     NewWidgetPath, 
		const FFocusEvent&     InFocusEvent) override;

private:

	/** @brief The wrap box that contains the inventory item widgets. */
	UPROPERTY(meta = (BindWidget))
	UWrapBox* ItemList;

	/** @brief The class of the inventory item widget to create for each inventory item. */
	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UDkInventoryItemWidget> InventoryItemWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Inventory")
	TSubclassOf<UDkInventoryContextMenuWidget> InventoryContextMenuWidgetClass;

	UPROPERTY()
	UDkInventoryContextMenuWidget* InventoryContextMenuWidget;

	/** @brief The inventory component that this widget is displaying. */
	UPROPERTY()
	UDkInventoryComponent* InventoryComponent;

	/** @brief The inventory item widgets that are currently displayed in the inventory. */
	TArray<UDkInventoryItemWidget*> InventoryItemWidgets;

	/** @brief A map of inventory item handles to their corresponding inventory item widgets. */
	TMap<FDkInventoryItemHandle, UDkInventoryItemWidget*> PopulatedItemEntryWidgets;

	/** @brief Spawns the context menu widget for the inventory item. */
	void SpawnContextMenuWidget();

	/** @brief Callback function for when an inventory item is added from the inventory. */
	void OnInventoryItemAdded(const UDkInventoryItem* NewInventoryItem);

	/** @brief Callback function for when an inventory item is removed from the inventory. */
	void OnInventoryItemRemoved(const FDkInventoryItemHandle& AssignedItemHandle);

	/** @brief Callback function for when the stack count of an inventory item changes. */
	void OnInventoryItemStackCountChanged(const FDkInventoryItemHandle& Handle, int NewStackCount);

	/** @brief Callback function for when an ability is committed from the inventory item. */
	void OnInventoryItemAbilityCommited(
		const FDkInventoryItemHandle& ItemHandle, 
		float						  CooldownDuration, 
		float						  CooldownRemaining);

	/** @brief Retrieves the next available slot in the inventory item list. */
	UDkInventoryItemWidget* GetNextAvailableSlot();

	/** @brief Handles the drag and drop operation when an inventory item is dropped onto another inventory item widget. */
	void HandleItemDragDropOperation(UDkInventoryItemWidget* DestinationWidget, UDkInventoryItemWidget* SourceWidget);

	/** @brief Sells the currently focused inventory item. */
	UFUNCTION()
	void SellFocusedItem();

	/** @brief Uses the currently focused inventory item. */
	UFUNCTION()
	void UseFocusedItem();

	/** @brief Sets the visibility of the context menu widget. */
	void SetContextMenuWidgetVisibility(bool bIsVisible);

	/** @brief Toggles the visibility of the context menu widget. */
	void ToggleContextMenuWidgetVisibility(const FDkInventoryItemHandle& SelectedItemHandle);

	/** @brief Clears the context menu widget from the viewport and resets the pointer. */
	void ClearContextMenuWidget();

	/** @brief The handle of the currently focused inventory item. */
	FDkInventoryItemHandle FocusedItemHandle;

};
