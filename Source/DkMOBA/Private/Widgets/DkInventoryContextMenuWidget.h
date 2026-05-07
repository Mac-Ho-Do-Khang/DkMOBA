#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"

#include "DkInventoryContextMenuWidget.generated.h"

/**
 * @brief Contextual popup widget offering Use and Sell actions for a selected inventory item.
 */
UCLASS()
class UDkInventoryContextMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Gets the event that is triggered when the sell button is clicked. */
	FOnButtonClickedEvent& GetSellButtonClickedEvent() const;

	/** @brief Gets the event that is triggered when the use button is clicked. */
	FOnButtonClickedEvent& GetUseButtonClickedEvent() const;

private:

	/** @brief The button widget for using the item. */
	UPROPERTY(meta = (BindWidget))
	UButton* UseButton;
	
	/** @brief The button widget for selling the item. */
	UPROPERTY(meta = (BindWidget))
	UButton* SellButton;

};
