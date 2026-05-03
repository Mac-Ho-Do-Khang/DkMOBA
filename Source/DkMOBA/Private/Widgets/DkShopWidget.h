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
 * 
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
	TObjectPtr<UTileView> ShopItemList;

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

	/** @brief A map that associates shop items with their corresponding widgets in the tile view. */
	UPROPERTY()
	TMap<const UDkPrimaryDA_ShopItem*, const UDkShopItemWidget*> ShopItemToWidgetMap;

	/** @brief The inventory component of the owner of this shop widget, used to manage purchases and gold. */
	UPROPERTY()
	TObjectPtr<UDkInventoryComponent> OwnerInventoryComponent;

};
