#include "Widgets/DkMainMenuWidget.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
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
	CreateSessionButton->OnClicked.AddDynamic(this, &UDkMainMenuWidget::OnCreateSessionButtonClicked);
	CreateSessionButton->SetIsEnabled(false);
	NewSessionNameText->OnTextChanged.AddDynamic(this, &UDkMainMenuWidget::OnNewSessionNameTextChanged);
}

void UDkMainMenuWidget::SwitchToMainWidget()
{
	if (MainSwitcher && MainRootWidget)
	{
		MainSwitcher->SetActiveWidget(MainRootWidget);
	}
}

void UDkMainMenuWidget::OnCreateSessionButtonClicked()
{
	if (DkGameInstance && DkGameInstance->IsLoggedIn())
	{
		DkGameInstance->RequestCreateAndJoinSession(FName{ NewSessionNameText->GetText().ToString() });
		SwitchToWaitingWidget(FText::FromString(TEXT("Creating Lobby")), true)
			.AddDynamic(this, &UDkMainMenuWidget::CancelSessionCreation);
	}
}

void UDkMainMenuWidget::OnNewSessionNameTextChanged(const FText& NewText)
{
	CreateSessionButton->SetIsEnabled(!NewText.IsEmpty());
}

void UDkMainMenuWidget::CancelSessionCreation()
{
	if (DkGameInstance)
	{
		DkGameInstance->CancelSessionCreation();
	}

	SwitchToMainWidget();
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
