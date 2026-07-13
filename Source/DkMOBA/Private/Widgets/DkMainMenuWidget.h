#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "GameplayTagContainer.h"

#include "DkMainMenuWidget.generated.h"

class UButton;
class UDkGameInstance;
class UDkLobbyEntryWidget;
class UDkWaitingWidget;
class UEditableText;
class UImage;
class UScrollBox;
class UTextBlock;
class UWidget;
class UWidgetSwitcher;

/**
 * @brief Main menu root widget handling login state, session creation, and lobby browser UI.
 */
UCLASS()
class UDkMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual void NativeConstruct() override;

// ----------------------------------------------------------------------------
//									Main
// ----------------------------------------------------------------------------

private:

	/** @brief The main switcher widget that contains the different menu screens */
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainSwitcher;

	/** @brief Cached reference to the game instance. */
	UPROPERTY()
	UDkGameInstance* DkGameInstance;

	/** @brief The root widget for the main menu screen. */
	UPROPERTY(meta = (BindWidget))
	UWidget* MainRootWidget;

	/** @brief Switches the main switcher to the main menu widget. */
	void SwitchToMainWidget();

// ----------------------------------------------------------------------------
//									Sessions
// ----------------------------------------------------------------------------

private:

	/** @brief The button used to create a session. */
	UPROPERTY(meta = (BindWidget))
	UButton* CreateSessionButton;

	/** @brief The button used to join a session. */
	UPROPERTY(meta = (BindWidget))
	UButton* JoinSessionButton;

	/** @brief The name of the session to create, entered by the user in the editable text box. */
	UPROPERTY(meta = (BindWidget))
	UEditableText* NewSessionNameText;

	/** @brief The scroll box that contains the list of available lobbies to join. */
	UPROPERTY(meta = (BindWidget))
	UScrollBox* LobbiesScrollBox;

	/** @brief The class of the lobby entry widget to use when populating the lobby list. */
	UPROPERTY(EditDefaultsOnly, Category = "Session")
	TSubclassOf<UDkLobbyEntryWidget> LobbyEntryWidgetClass;

	/** @brief Callback for when the create session button is clicked. */
	UFUNCTION()
	void OnCreateSessionButtonClicked();

	/** @brief Callback for when the join session button is clicked. */
	UFUNCTION()
	void OnJoinSessionButtonClicked();

	/** @brief Callback for when the text in the new session name editable text box changes. */
	UFUNCTION()
	void OnNewSessionNameTextChanged(const FText& NewText);

	/** @brief Callback for when the cancel button in the waiting widget is clicked while creating a session. */
	UFUNCTION()
	void CancelSessionCreation();

	/** @brief Callback for when joining a session fails. */
	void OnJoinSessionFailed();

	/** @brief Callback for when a lobby entry is selected. */
	void OnSessionEntrySelected(const FString& SessionIdStr);

	/** @brief Updates the displayed lobby list to show all currently available sessions. */
	void UpdateLobbyList(const TArray<FOnlineSessionSearchResult>& SearchResults);

	/** @brief Cached session ID string for the currently selected session, used to maintain selection across lobby list updates. */
	FString CurrentlySelectedSessionIdStr{ "" };

// ----------------------------------------------------------------------------
//									Login
// ----------------------------------------------------------------------------

private:

	/** @brief The root widget for the login screen. */
	UPROPERTY(meta = (BindWidget))
	UWidget* LoginRootWidget;

	/** @brief The button used to initiate the login process. */
	UPROPERTY(meta = (BindWidget))
	UButton* LoginButton;

	/** @brief Callback for when the login button is clicked. */
	UFUNCTION()
	void OnLoginButtonClicked();
	
	/** @brief Callback for when the login process is completed. */
	void LoginCompleted(bool bSuccess, const FString& PlayerNickname, const FString& ErrorMessage);

// ----------------------------------------------------------------------------
//								Waiting Operations
// ----------------------------------------------------------------------------
	
private:

	/** @brief The waiting widget used to display information about ongoing operations. */
	UPROPERTY(meta = (BindWidget))
	UDkWaitingWidget* WaitingWidget;

	/** @brief Switches the main switcher to the waiting widget and sets the provided text and cancel button visibility */
	FOnButtonClickedEvent& SwitchToWaitingWidget(const FText& WaitInfoText, bool bAllowCancel = false);

// ----------------------------------------------------------------------------
//									Audio
// ----------------------------------------------------------------------------

private:

	/**
	 * @brief Tag identifying the main menu to the game instance's menu audio table.
	 *
	 * The main menu and lobby share a level, so music is driven by the widget rather than the level.
	 * Assign the same track as the lobby's entry for continuous playback across the main -> lobby swap,
	 * or a distinct one to cross-fade.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	FGameplayTag MainMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.MainMenu")) };

};
