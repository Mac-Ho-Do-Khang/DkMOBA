#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkItemWidget.generated.h"

class UDkItemTooltipWidget;
class UDkPrimaryDA_ShopItem;
class UImage;
class UTextBlock;

/**
 * @brief Base widget for displaying a single item icon with tooltip support and mouse-click handling.
 *
 * Subclasses override `OnLeftMouseButtonClicked` and `OnRightMouseButtonClicked` to
 * provide item-type-specific interaction behavior.
 */
UCLASS()
class UDkItemWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** @brief Called when the widget is constructed. */
	virtual void NativeConstruct() override;

	/** @brief Sets the item icon displayed in the widget. */
	virtual void SetItemIcon(UTexture2D* NewIcon);

protected:

	/** @brief Creates and sets the tooltip widget for the given shop item. */
	UDkItemTooltipWidget* SetTooltipWidget(const UDkPrimaryDA_ShopItem* ShopItem);

	/** @brief Gets the image widget representing the item icon. */
	UImage* GetItemIcon();

private:

	/** @brief The image widget representing the item icon. */
	UPROPERTY(meta = (BindWidget))
	UImage* ItemIcon;

	/** @brief The class of the tooltip widget to display when hovering over the item. */
	UPROPERTY(EditDefaultsOnly, Category = "Tooltip")
	TSubclassOf<UDkItemTooltipWidget> ItemTooltipWidgetClass;

	/** @brief Called when the mouse button is pressed down on the widget. */
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	/** @brief Called when the mouse button is released on the widget. */
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	/** @brief Called when the right mouse button is clicked on the widget. */
	virtual void OnRightMouseButtonClicked();

	/** @brief Called when the left mouse button is clicked on the widget. */
	virtual void OnLeftMouseButtonClicked();

};
