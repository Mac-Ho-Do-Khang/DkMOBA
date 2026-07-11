#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkShopWidget.generated.h"

class UDkInventoryComponent;
class UDkItemTreeWidget;
class UDkPrimaryDA_ShopItem;
class UDkShopItemWidget;
class UTileView;

/**
 * @brief Widget displaying the shop's item catalog and crafting combination tree.
 *
 * Asynchronously loads all shop items via the Asset Manager, populates a tile view,
 * and shows the selected item's combination tree when an item is clicked.
 */
UCLASS()
class UDkShopWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Called when the widget is constructed. */
	virtual void NativeConstruct() override;

private:

	/** @brief The tile view widget representing the list of shop items. */
	UPROPERTY(meta=(BindWidget))
	UTileView* ShopItemList;

	/** @brief The item tree widget used to display the combinations for the selected shop item. */
	UPROPERTY(meta=(BindWidget))
	UDkItemTreeWidget* ShopItemCombinationTree;

	/** @brief Loads the shop items and populates the tile view. */
	void LoadShopItems();

	/** @brief Called when the shop items have finished loading. */
	void OnShopItemsLoadFinished();

	/** @brief Called when a shop item widget is generated for an item in the tile view. */
	void OnShopItemWidgetGenerated(UUserWidget& GeneratedWidget);

	/** @brief Displays the possible combinations for the selected shop item in the UI. */
	void ShowShopItemCombinationTree(const UDkShopItemWidget* SelectedShopItemWidget);

	/** @brief Re-applies the selection highlight to the shop item widgets, using the tree's highlight style. */
	void RefreshSelectedItemHighlight();

	/** @brief A map that associates shop items with their corresponding widgets in the tile view. */
	UPROPERTY()
	TMap<const UDkPrimaryDA_ShopItem*, UDkShopItemWidget*> ShopItemToWidgetMap;

	/** @brief The shop item currently selected (its combination tree is shown and its widget is highlighted). */
	UPROPERTY()
	const UDkPrimaryDA_ShopItem* SelectedShopItem;

	/** @brief The inventory component of the owner of this shop widget, used to manage purchases and gold. */
	UPROPERTY()
	UDkInventoryComponent* OwnerInventoryComponent;

};
