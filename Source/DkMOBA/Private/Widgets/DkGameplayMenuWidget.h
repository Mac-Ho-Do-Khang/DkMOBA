#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"

#include "DkGameplayMenuWidget.generated.h"

class UButton;
class UTextBlock;

/**
 * @brief In-game pause and end-screen menu widget providing Resume, Main Menu, and Quit buttons.
 */
UCLASS()
class UDkGameplayMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Called when the widget is constructed; binds the main menu and quit button click events. */
	virtual void NativeConstruct() override;

// ----------------------------------------------------------------------------
//						Menu Title
// ----------------------------------------------------------------------------

public:

	/** @brief Sets the title text of the menu. */
	void SetMenuTitleText(const FString& NewTitle);

private:

	/** @brief The title text of the menu. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* MenuTitleText;

// ----------------------------------------------------------------------------
//						Buttons
// ----------------------------------------------------------------------------

public:

	/** @brief Returns the resume button's click event delegate so callers can bind their own resume handling. */
	FOnButtonClickedEvent& GetOnResumeButtonClickedEventDelegate();

	/** @brief Shows or hides the resume button (e.g. hidden on the win/lose end screen, where there is nothing to resume). */
	void SetResumeButtonVisibility(bool bVisible);

	/** @brief Delegate function for the main menu button click event. */
	UFUNCTION()
	void OnMainMenuButtonClicked();

	/** @brief Delegate function for the quit button click event. */
	UFUNCTION()
	void OnQuitButtonClicked();

private:

	/** @brief The button to resume the game. */
	UPROPERTY(meta = (BindWidget))
	UButton* ResumeButton;

	/** @brief The button to return to the main menu. */
	UPROPERTY(meta = (BindWidget))
	UButton* MainMenuButton;

	/** @brief The button to quit the game. */
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;

};
