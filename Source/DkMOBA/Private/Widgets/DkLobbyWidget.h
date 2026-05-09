#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkLobbyWidget.generated.h"

class UButton;
class UDkTeamSelectionWidget;
class UUniformGridPanel;
class UWidget;
class UWidgetSwitcher;

/**
 * 
 */
UCLASS()
class UDkLobbyWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	/** @brief Initializes the widget and binds necessary events. */
	virtual void NativeConstruct() override;

private:

	/** @brief The root widget of the lobby, used to switch between different lobby states. */
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainSwitcher;

	/** @brief The root widget of the team selection state. */
	UPROPERTY(meta = (BindWidget))
	UWidget* TeamSelectionRoot;

	/** @brief The button used to start the hero selection phase. */
	UPROPERTY(meta = (BindWidget))
	UButton* StartHeroSelectionButton;

	/** @brief The grid panel used to display the team selection slots. */
	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel* TeamSelectionSlotGridPanel;
	
	/** @brief The class of the team selection widget to use for each player slot. */
	UPROPERTY(EditDefaultsOnly, Category = "Team Selection")
	TSubclassOf<UDkTeamSelectionWidget> TeamSelectionWidgetClass;

	/** @brief The team selection widgets for each player slot. */
	UPROPERTY()
	TArray<UDkTeamSelectionWidget*> TeamSelectionSlots;

	/** @brief Clears and populates the team selection slots. */
	void ClearAndPopulateTeamSelectionSlots();

	/** @brief Called when a team selection slot is selected. */
	void OnSlotSelected(uint8 NewSlotId);

};
