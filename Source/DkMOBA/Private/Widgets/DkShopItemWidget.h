#pragma once

#include "CoreMinimal.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "Styling/SlateBrush.h"
#include "Widgets/DkItemWidget.h"
#include "Widgets/DkTreeNodeInterface.h"

#include "DkShopItemWidget.generated.h"

struct FDkHighlightBorderStyle;
class UDkPrimaryDA_ShopItem;
class UDkShopItemWidget;
class UListView;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnShopItemPurchaseIssuedDelegate, const UDkPrimaryDA_ShopItem*);
DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnShopItemSelectedDelegate, const UDkShopItemWidget*);

/**
 * @brief List-entry widget representing a purchasable item in the shop tile view.
 *
 * Implements `IUserObjectListEntry` for tile-view integration and `IDkTreeNodeInterface`
 * to participate in the item crafting tree. Broadcasts purchase and selection events.
 */
UCLASS()
class UDkShopItemWidget : public UDkItemWidget, public IUserObjectListEntry, public IDkTreeNodeInterface
{
	GENERATED_BODY()

public:

	FDkOnShopItemPurchaseIssuedDelegate OnShopItemPurchaseIssued;
	FDkOnShopItemSelectedDelegate OnShopItemClicked;

	/** @brief Called when the list item object is set. */
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	/** @brief Gets the shop item associated with this widget. */
	FORCEINLINE const UDkPrimaryDA_ShopItem* GetShopItem() const { return ShopItem; }

	/**
	 * @brief Shows or hides a highlight outline around this item (e.g. to mark it as the selected shop item).
	 *
	 * @param bInHighlighted Whether the highlight should be shown.
	 * @param Style			 The outline style to draw with when highlighted.
	 */
	void SetHighlighted(bool bInHighlighted, const FDkHighlightBorderStyle& Style);

private:

	/** @brief Draws the item plus, when selected, the highlight outline on top. */
	virtual int32 NativePaint(
		const FPaintArgs&        Args,
		const FGeometry&         AllottedGeometry,
		const FSlateRect&        MyCullingRect,
		FSlateWindowElementList& OutDrawElements,
		int32                    LayerId,
		const FWidgetStyle&      InWidgetStyle,
		bool                     bParentEnabled) const override;

	/** @brief Whether this item is currently highlighted (drawn with an outline). */
	bool bIsHighlighted{ false };

	/** @brief Cached outline brush used while highlighted (rebuilt whenever the highlight is (re)enabled). */
	FSlateBrush HighlightBrush;

	/** @brief How far the highlight outline is inset from this widget's edges on each side. */
	FMargin HighlightPadding{ 0.f };


	/** @brief The shop item data associated with this widget. */
	UPROPERTY()
	const UDkPrimaryDA_ShopItem* ShopItem;

	const UListView* ParentListView;

	/** @brief Called when the right mouse button is clicked on the widget. */
	virtual void OnRightMouseButtonClicked() override;

	/** @brief Called when the left mouse button is clicked on the widget. */
	virtual void OnLeftMouseButtonClicked() override;

	/** @brief Copies the necessary properties of the source widget to the target widget. */
	void CopyShopItemWidget(const UDkShopItemWidget* SourceWidget);

	/** @brief Initializes the widget with the given shop item data. */
	void InitializeWithShopItem(const UDkPrimaryDA_ShopItem* NewShopItem);

	TArray<const IDkTreeNodeInterface*> ConvertShopItemsToInterfaces(const TArray<const UDkPrimaryDA_ShopItem*>& ShopItems) const;

public: // IDkTreeNodeInterface

	virtual UUserWidget* GetWidget() const override;

	virtual TArray<const IDkTreeNodeInterface*> GetInputs() const override;

	virtual TArray<const IDkTreeNodeInterface*> GetOutputs() const override;

	virtual const UObject* GetItemObject() const override;

};
