#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"

#include "DkInventoryContextMenuWidget.generated.h"

/**
 * 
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
	TObjectPtr<UButton> UseButton;
	
	/** @brief The button widget for selling the item. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SellButton;

};
