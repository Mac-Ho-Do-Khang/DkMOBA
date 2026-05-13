#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkMainMenuWidget.generated.h"

class UButton;
class UDkGameInstance;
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
	
};
