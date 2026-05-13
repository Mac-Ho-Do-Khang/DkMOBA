#include "Widgets/DkMainMenuWidget.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Components/WidgetSwitcher.h"
#include "Framework/DkGameInstance.h"
#include "Widgets/DkWaitingWidget.h"

void UDkMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	DkGameInstance = GetGameInstance<UDkGameInstance>();
	if (DkGameInstance)
	{
		DkGameInstance->OnLoginCompleted.AddUObject(this, &UDkMainMenuWidget::LoginCompleted);
		if (DkGameInstance->IsLoggedIn())
		{
			SwitchToMainWidget();
		}
	}

	LoginButton->OnClicked.AddDynamic(this, &UDkMainMenuWidget::OnLoginButtonClicked);
}

void UDkMainMenuWidget::SwitchToMainWidget()
{
	if (MainSwitcher && MainRootWidget)
	{
		MainSwitcher->SetActiveWidget(MainRootWidget);
	}
}

void UDkMainMenuWidget::OnLoginButtonClicked()
{
	UE_LOG(LogTemp, Log, TEXT("Login button clicked!"));
	if (DkGameInstance && !DkGameInstance->IsLoggingIn() && !DkGameInstance->IsLoggedIn())
	{
		DkGameInstance->ClientAccountPortalLogin();
		SwitchToWaitingWidget(FText::FromString(TEXT("Logging in...")), false);
	}
}

void UDkMainMenuWidget::LoginCompleted(bool bSuccess, const FString& PlayerNickname, const FString& ErrorMessage)
{
	UE_LOG(LogTemp, Log, TEXT("Login completed! Success: %s, PlayerNickname: %s, ErrorMessage: %s"), bSuccess ? TEXT("true") : TEXT("false"), *PlayerNickname, *ErrorMessage);
	SwitchToMainWidget();
}

FOnButtonClickedEvent& UDkMainMenuWidget::SwitchToWaitingWidget(const FText& WaitInfoText, bool bAllowCancel)
{
	MainSwitcher->SetActiveWidget(WaitingWidget);
	WaitingWidget->SetWaitInfoText(WaitInfoText, bAllowCancel);
	return WaitingWidget->ClearAndGetButtonClickedEvent();
}
