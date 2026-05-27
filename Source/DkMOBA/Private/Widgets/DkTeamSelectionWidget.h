#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkTeamSelectionWidget.generated.h"

class UButton;
class UTextBlock;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnSlotClickedDelegate, uint8 /*SlotId*/);

/**
 * @brief Team selection slot widget that lets a player claim a lobby slot.
 */
UCLASS()
class UDkTeamSelectionWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief The delegate to call when the select button is clicked. */
	FDkOnSlotClickedDelegate OnSlotClicked;

	/** @brief Initializes the widget. */
	virtual void NativeConstruct() override;

	/** @brief Sets the slot id for this widget. */
	void SetSlotId(uint8 InSlotId) { SlotId = InSlotId; }

	/** @brief Updates the information text for this widget. */
	void UpdateSlotInformation(const FString& PlayerNickName);

private:

	/** @brief The button to select the team. */
	UPROPERTY(meta = (BindWidget))
	UButton* SelectButton;

	/** @brief The text block to display information about the team. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* InformationText;

	/** @brief The function to call when the select button is clicked. */
	UFUNCTION()
	void OnSelectButtonClicked();

	/** @brief The id of the team to select. */
	uint8 SlotId;

};
