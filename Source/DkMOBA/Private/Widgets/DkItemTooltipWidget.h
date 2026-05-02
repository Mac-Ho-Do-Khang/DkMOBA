#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkItemTooltipWidget.generated.h"

class UDkPrimaryDA_ShopItem;
class UImage;
class UTextBlock;

/**
 * 
 */
UCLASS()
class UDkItemTooltipWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Sets the item information to be displayed in the tooltip. */
	void SetItem(const UDkPrimaryDA_ShopItem* ShopItem);

	/** @brief Sets the price to be displayed in the tooltip. */
	void SetPrice(float Price);

private:

	/** @brief The image widget representing the item icon. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> ItemIconImage;

	/** @brief The text block widget representing the item name. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;

	/** @brief The text block widget representing the item description. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemDescriptionText;

	/** @brief The text block widget representing the item price. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemPriceText;

};
