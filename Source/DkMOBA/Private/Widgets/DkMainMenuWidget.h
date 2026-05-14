#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"

#include "DkMainMenuWidget.generated.h"

class UButton;
class UDkGameInstance;
class UDkWaitingWidget;
class UEditableText;
class UImage;
class UTextBlock;
class UWidget;
class UWidgetSwitcher;

/**
 * 
 */
UCLASS()
class UDkMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	virtual void NativeConstruct() override;

private:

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
//									Session
// ----------------------------------------------------------------------------

private:

	/** @brief The button used to create a session. */
	UPROPERTY(meta = (BindWidget))
	UButton* CreateSessionButton;

	UPROPERTY(meta = (BindWidget))
	UEditableText* NewSessionNameText;

	/** @brief Callback for when the create session button is clicked. */
	UFUNCTION()
	void OnCreateSessionButtonClicked();

	/** @brief Callback for when the text in the new session name editable text box changes. */
	UFUNCTION()
	void OnNewSessionNameTextChanged(const FText& NewText);

	/** @brief Callback for when the cancel button in the waiting widget is clicked while creating a session. */
	UFUNCTION()
	void CancelSessionCreation();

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

};
