#pragma once

#include "CoreMinimal.h"
#include "Widgets/DkItemWidget.h"
#include "Inventory/DkInventoryItem.h"

#include "DkInventoryItemWidget.generated.h"

class UDkInventoryItem;
class UDkInventoryItemDragDropOperation;
class UDkInventoryItemWidget;
class UImage;
class UTextBlock;

DECLARE_MULTICAST_DELEGATE_TwoParams(FDkOnInventoryItemDropped, UDkInventoryItemWidget* /*DestinationWidget*/, UDkInventoryItemWidget* /*SourceWidget*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnButtonClicked, const FDkInventoryItemHandle& /*ClickedItemHandle*/);

/**
 * 
 */
UCLASS()
class UDkInventoryItemWidget : public UDkItemWidget
{
	GENERATED_BODY()

public:

	/** @brief Called when the widget is constructed. */
	virtual void NativeConstruct() override;

	void UpdateInventoryItem(const UDkInventoryItem* NewInventoryItem);

	/** @brief Whether the widget is currently displaying an item or is empty. */
	bool IsEmpty() const;

	/** @brief Gets the slot number in the inventory where this item is located. */
	FORCEINLINE int GetInventoryItemSlotNumber() const { return InventoryItemSlotNumber; }

	/** @brief Sets the slot number in the inventory where this item is located. */
	void SetInventoryItemSlotNumber(int NewSlotNumber) { InventoryItemSlotNumber = NewSlotNumber; }

	/** @brief Empty the inventory slot, hiding any displayed data and resetting the visual state. */
	void EmptySlot();

	/** @brief Updates the displayed stack count for the inventory item. */
	void UpdateStackCount();

	/** @brief Gets the texture to display for the inventory item. */
	UTexture2D* GetIconTexture() const;

	/** @brief Gets the inventory item currently associated with this widget. */
	const UDkInventoryItem* GetInventoryItem();

	/** @brief Gets a handle to the inventory item currently associated with this widget. */
	FDkInventoryItemHandle GetInventoryItemHandle() const;

	FDkOnInventoryItemDropped OnInventoryItemDropped;
	FDkOnButtonClicked OnLeftButtonClicked;
	FDkOnButtonClicked OnRightButtonClicked;

private:

	/** @brief The texture to display when the inventory slot is empty. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	TObjectPtr<UTexture2D> EmptyIconTexture;

	/** @brief The number of items in the stack. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StackCountText;

	/** @brief The cooldown count for the item, if applicable. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CooldownCountText;

	/** @brief The cooldown duration for the item, if applicable. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CooldownDurationText;

	/** @brief The mana cost for using the item, if applicable. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ManaCostText;

	/** @brief The inventory item associated with this widget. */
	UPROPERTY()
	const UDkInventoryItem* InventoryItem;

	/** @brief The slot number in the inventory where this item is located. */
	UPROPERTY()
	int InventoryItemSlotNumber;

	/** @brief Called when the right mouse button is clicked on this inventory item. */
	virtual void OnRightMouseButtonClicked() override;

	/** @brief Called when the left mouse button is clicked on this inventory item. */
	virtual void OnLeftMouseButtonClicked() override;

// ----------------------------------------------------------------------------
//								Drag and Drop
// ----------------------------------------------------------------------------

private:

	/** @brief Called when a drag operation is detected on this widget. */
	virtual void NativeOnDragDetected(
		const FGeometry&	 InGeometry, 
		const FPointerEvent& InMouseEvent, 
		UDragDropOperation*& OutOperation) override;

	/** @brief Called when a drag operation is dropped onto this widget. */
	virtual bool NativeOnDrop(
		const FGeometry&	  InGeometry, 
		const FDragDropEvent& InDragDropEvent, 
		UDragDropOperation*   InOperation) override;

	/** @brief The class of the drag and drop operation to create when dragging this inventory item. */
	UPROPERTY(EditDefaultsOnly, Category = "Drag and Drop")
	TSubclassOf<UDkInventoryItemDragDropOperation> DragDropOperationClass;

// ----------------------------------------------------------------------------
//							Gameplay Ability System
// ----------------------------------------------------------------------------

public:

	/** @brief Starts the cooldown display for the inventory item. */
	void StartCooldown(float CooldownDuration, float CooldownRemaining);

};
