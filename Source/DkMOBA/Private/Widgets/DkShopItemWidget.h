#pragma once

#include "CoreMinimal.h"
#include "Widgets/DkItemWidget.h"
#include "Blueprint/IUserObjectListEntry.h"

#include "DkShopItemWidget.generated.h"

class UDkPrimaryDA_ShopItem;
class UDkShopItemWidget;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnShopItemPurchaseIssuedDelegate, const UDkPrimaryDA_ShopItem*);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnShopItemSelectedDelegate, const UDkShopItemWidget*);

/**
 * 
 */
UCLASS()
class UDkShopItemWidget : public UDkItemWidget, public IUserObjectListEntry
{
	GENERATED_BODY()

public:

	/** @brief Broadcasts when a purchase of the shop item is issued */
	FOnShopItemPurchaseIssuedDelegate OnShopItemPurchaseIssued;

	/** @brief Broadcasts when this shop item widget is selected in the UI */
	FOnShopItemSelectedDelegate OnShopItemClicked;

	/** @brief Called when the list item object is set. */
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	/** @brief Gets the shop item associated with this widget. */
	FORCEINLINE const UDkPrimaryDA_ShopItem* GetShopItem() const { return ShopItem; }

private:

	/** @brief The shop item data associated with this widget. */
	UPROPERTY()
	const UDkPrimaryDA_ShopItem* ShopItem;

	/** @brief Called when the right mouse button is clicked on the widget. */
	virtual void OnRightMouseButtonClicked() override;

	/** @brief Called when the left mouse button is clicked on the widget. */
	virtual void OnLeftMouseButtonClicked() override;

};
