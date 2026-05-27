#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"

#include "DkWaitingWidget.generated.h"

class UTextBlock;

/**
 * @brief Generic waiting-state widget with informational text and optional cancel action.
 */
UCLASS()
class UDkWaitingWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** @brief Called when the underlying slate widget is constructed. */
	virtual void NativeConstruct() override;

	/** @brief Clears the button's OnClicked event and returns a reference to it for binding. */
	FOnButtonClickedEvent& ClearAndGetButtonClickedEvent();

	/** @brief Sets the text to display in the waiting widget and whether the cancel button should be visible. */
	void SetWaitInfoText(const FText& InText, bool bAllowCancel = false);

private:
	
	/** @brief The button that allows the user to cancel the waiting operation. */
	UPROPERTY(meta = (BindWidget))
	UButton* CancelButton;
	
	/** @brief The text block that displays information about the waiting operation. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* WaitingInfoText;

};
