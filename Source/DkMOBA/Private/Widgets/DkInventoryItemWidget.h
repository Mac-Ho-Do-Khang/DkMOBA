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
 * @brief Widget representing a single inventory slot, displaying item icon, stack count,
 * and cooldown information.
 *
 * Supports drag-and-drop reordering and broadcasts left- and right-click events for
 * inventory interaction. Slots can be emptied or updated as items change.
 */
UCLASS()
class UDkInventoryItemWidget : public UDkItemWidget
{
	GENERATED_BODY()

public:

	/** @brief Called when the widget is constructed. */
	virtual void NativeConstruct() override;

	/** @brief Updates the widget to display the given inventory item. */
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
	UTexture2D* EmptyIconTexture;

	/** @brief The number of items in the stack. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* StackCountText;

	/** @brief The cooldown count for the item, if applicable. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* CooldownCountText;

	/** @brief The cooldown duration for the item, if applicable. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* CooldownDurationText;

	/** @brief The mana cost for using the item, if applicable. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ManaCostText;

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

private:

	/** @brief Sets the item icon texture. */
	virtual void SetItemIcon(UTexture2D* NewIcon) override;

	/** @brief Updates the display of whether the granted ability can currently be cast. */
	void UpdateCanAbilityCastDisplay(bool bCanCast);

	/** @brief Binds the delegate to listen for changes in whether the granted ability can be cast. */
	void BindCanCastAbilityDelegate();

	/** 
	 * @brief Unbinds the delegate for changes in whether the granted ability can be cast.
	 * 
	 * @note Must be done before updating the InventoryItem reference, 
	 * otherwise we might be unbinding from the delegate of a different inventory item than the one we are intending to update
	 */
	void UnbindCanCastAbilityDelegate();

	/**
	 * @brief The name of the material parameter used to set the cooldown progress of the ability icon.
	 *
	 * Pass as a value between 0 (just used) and 1 (fully available).
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Cooldown")
	FName CooldownAmountMaterialParameterName{ "AbilityCooldownPercent" };

	/** @brief The name of the material parameter used to display the item icon texture. */
	UPROPERTY(EditDefaultsOnly, Category = "Cooldown")
	FName IconTextureParameterName{ "AbilityIcon" };

	/**
	 * @brief The name of the material parameter used to indicate whether the ability is currently
	 * castable (e.g., learnt or not, enough resources to cast, etc.).
	 *
	 * Pass as a value of 1 for true and 0 for false.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Cooldown")
	FName AbilityCastableMaterialParameterName{ "AbilityCastable" };

	/** @brief The interval at which to update the cooldown display while an item is on cooldown. */
	UPROPERTY(EditDefaultsOnly, Category = "Cooldown")
	float CooldownUpdateInterval{ .1f };

	/** @brief Timer handle for managing the cooldown duration. */
	FTimerHandle CooldownTimerHandle;

	/** @brief Timer handle for managing the cooldown update interval. */
	FTimerHandle CooldownUpdateTimerHandle;

	/** @brief Called when the cooldown duration has finished. */
	void OnCooldownFinished();

	/** @brief Called at regular intervals while the item is on cooldown to update the displayed cooldown time. */
	void UpdateCooldown();

	/** @brief Resets the cooldown display. */
	void ClearCooldown();

	/** @brief The total duration of the cooldown for the inventory item. */
	float CooldownTimeDuration{ 0.f };

	/** @brief The remaining time on the cooldown for the inventory item. */
	float CooldownTimeRemaining{ 0.f };

	/** @brief The number of decimal places to display for cooldown times. */
	FNumberFormattingOptions CooldownNumberFormatOptions;

};
