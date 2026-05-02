#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkShopWidget.generated.h"

class UDkInventoryComponent;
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

	/** @brief Loads the shop items and populates the tile view. */
	void LoadShopItems();

	/** @brief Called when the shop items have finished loading. */
	void OnShopItemsLoadFinished();

	/** @brief Called when a shop item widget is generated for an item in the tile view. */
	void OnShopItemWidgetGenerated(UUserWidget& GeneratedWidget);

	/** @brief A map that associates shop items with their corresponding widgets in the tile view. */
	UPROPERTY()
	TMap<const UDkPrimaryDA_ShopItem*, const UDkShopItemWidget*> ShopItemToWidgetMap;

	/** @brief The inventory component of the owner of this shop widget, used to manage purchases and gold. */
	UPROPERTY()
	TObjectPtr<UDkInventoryComponent> OwnerInventoryComponent;

};
