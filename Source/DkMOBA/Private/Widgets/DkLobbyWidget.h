#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "Player/DkPlayerInformationTypes.h"

#include "DkLobbyWidget.generated.h"

class ADkCharacterDisplay;
class ADkLobbyPlayerController;
class ADkGameStateBase;
class ADkPlayerState;
class UButton;
class UDkAbilityListView;
class UDkPlayerTeamLayoutWidget;
class UDkTeamSelectionWidget;
class UTileView;
class UUniformGridPanel;
class UWidget;
class UWidgetSwitcher;

/**
 * @brief Lobby root widget coordinating team selection, hero selection, and start-match actions.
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

	/** @brief The root widget of the hero selection state. */
	UPROPERTY(meta = (BindWidget))
	UWidget* HeroSelectionRoot;

	/** @brief The button used to start the hero selection phase. */
	UPROPERTY(meta = (BindWidget))
	UButton* StartHeroSelectionButton;

	/** @brief The grid panel used to display the team selection slots. */
	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel* TeamSelectionSlotGridPanel;
	
	/** @brief The tile view used to display the character selection during hero selection. */
	UPROPERTY(meta = (BindWidget))
	UTileView* CharacterSelectionTileView;

	/** @brief The ability list view used to display the abilities of the currently selected character. */
	UPROPERTY(meta = (BindWidget))
	UDkAbilityListView* AbilityListView;

	/** @brief The class of the team layout widget used to display the player selections for each team. */
	UPROPERTY(meta = (BindWidget))
	UDkPlayerTeamLayoutWidget* PlayerTeamLayoutWidget;

	/** @brief The button used to start the match after hero selection is complete. */
	UPROPERTY(meta = (BindWidget))
	UButton* StartMatchButton;

	/** @brief The class of the team selection widget to use for each player slot. */
	UPROPERTY(EditDefaultsOnly, Category = "Team Selection")
	TSubclassOf<UDkTeamSelectionWidget> TeamSelectionWidgetClass;

	/** @brief The team selection widgets for each player slot. */
	UPROPERTY()
	TArray<UDkTeamSelectionWidget*> TeamSelectionSlots;

	/** @brief The lobby player controller associated with this widget. */
	UPROPERTY()
	ADkLobbyPlayerController* LobbyPlayerController;

	/** @brief The player state associated with this widget. */
	UPROPERTY()
	ADkPlayerState* DkPlayerState;

	/** @brief Clears and populates the team selection slots. */
	void ClearAndPopulateTeamSelectionSlots();

	/** @brief Called when a team selection slot is selected. */
	void OnSlotSelected(uint8 NewSlotId);

	/** @brief Called when a character is selected in the character selection tile view. */
	void OnCharacterSelected(UObject* SelectedObject);

	/** @brief Updates the player selection display based on the current player selections. */
	void UpdatePlayerSelectionDisplay(const TArray<FDkPlayerSelectionInformation>& PlayerSelections);

	/** @brief Called when the start hero selection button is clicked. */
	UFUNCTION()
	void OnStartHeroSelectionButtonClicked();

	/** @brief Called when the start match button is clicked. */
	UFUNCTION()
	void OnStartMatchButtonClicked();

	/** @brief Called when the character definitions have finished loading. */
	void OnCharactersDefinitionLoaded();

	/** @brief Switches the lobby widget to the hero selection screen. */
	void SwitchToHeroSelection();

// ----------------------------------------------------------------------------
//									Game State
// ----------------------------------------------------------------------------

private:

	/** 
	 * @brief Configures the lobby widget based on the current game state.
	 * 
	 * Upon lobby widget construction, the game state may not be updated with the current lobby information, 
	 * so this function ensures that the lobby widget reflects the current game state accurately.
	 */
	void ConfigureGameState();

	/** @brief The game state associated with this widget. */
	UPROPERTY()
	ADkGameStateBase* DkGameState;

	/** @brief Timer handle for periodically checking the game state configuration. */
	FTimerHandle GameStateConfigurationTimerHandle;

// ----------------------------------------------------------------------------
//								Character Display
// ----------------------------------------------------------------------------

private:

	/** @brief The class of the character display actor to spawn for displaying the selected character. */
	UPROPERTY(EditDefaultsOnly, Category = "Character Display")
	TSubclassOf<ADkCharacterDisplay> CharacterDisplayClass;

	/** @brief The character display actor used to show the currently selected character. */
	UPROPERTY()
	ADkCharacterDisplay* CharacterDisplay;

	/** @brief Spawns the character display actor. */
	void SpawnCharacterDisplay();

	/** @brief Updates the character display based on the currently selected character. */
	void UpdateCharacterDisplay(const FDkPlayerSelectionInformation& PlayerSelection);

// ----------------------------------------------------------------------------
//									Audio
// ----------------------------------------------------------------------------

private:

	/**
	 * @brief Tag identifying the lobby to the game instance's menu audio table.
	 *
	 * The lobby and main menu share a level, so music is driven by the widget rather than the level.
	 * Assign the same track as the main menu's entry for continuous playback across the main -> lobby
	 * swap, or a distinct one to cross-fade.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	FGameplayTag LobbyMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.Lobby")) };

};
