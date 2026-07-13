#include "Widgets/DkMainMenuWidget.h"
#include "Components/Button.h"
#include "Components/EditableText.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Components/WidgetSwitcher.h"
#include "Audio/DkMusicSubsystem.h"
#include "Framework/DkGameInstance.h"
#include "Network/DkNetworkStatics.h"
#include "OnlineSessionSettings.h"
#include "Widgets/DkLobbyEntryWidget.h"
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

		DkGameInstance->OnJoinSessionFailed.AddUObject(this, &UDkMainMenuWidget::OnJoinSessionFailed);
		DkGameInstance->OnGlobalSessionSearchCompleted.AddUObject(this, &UDkMainMenuWidget::UpdateLobbyList);
		DkGameInstance->StartGlobalSessionSearch();
	}

	LoginButton->OnClicked.AddDynamic(this, &UDkMainMenuWidget::OnLoginButtonClicked);
	CreateSessionButton->OnClicked.AddDynamic(this, &UDkMainMenuWidget::OnCreateSessionButtonClicked);
	CreateSessionButton->SetIsEnabled(false);
	JoinSessionButton->OnClicked.AddDynamic(this, &UDkMainMenuWidget::OnJoinSessionButtonClicked);
	JoinSessionButton->SetIsEnabled(false);
	NewSessionNameText->OnTextChanged.AddDynamic(this, &UDkMainMenuWidget::OnNewSessionNameTextChanged);

	if (UDkMusicSubsystem* MusicSubsystem{ UDkMusicSubsystem::Get(this) })
	{
		MusicSubsystem->ApplyMenuAudio(MainMenuAudioTag);
	}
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

void UDkMainMenuWidget::OnJoinSessionButtonClicked()
{
	if (DkGameInstance && !CurrentlySelectedSessionIdStr.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("Join session button clicked! Selected session ID: %s"), *CurrentlySelectedSessionIdStr);

		if (DkGameInstance->JoinSessionWithId(CurrentlySelectedSessionIdStr))
		{
			SwitchToWaitingWidget(FText::FromString(TEXT("Joining Lobby")), false);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Join session button clicked but no session is selected!"));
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

void UDkMainMenuWidget::OnJoinSessionFailed()
{
	SwitchToMainWidget();
}

void UDkMainMenuWidget::OnSessionEntrySelected(const FString& SelectedSessionIdStr)
{
	CurrentlySelectedSessionIdStr = SelectedSessionIdStr;
}

void UDkMainMenuWidget::UpdateLobbyList(const TArray<FOnlineSessionSearchResult>& SearchResults)
{
	UE_LOG(LogTemp, Warning, TEXT("Updating lobby list with %d search results"), SearchResults.Num());

	LobbiesScrollBox->ClearChildren();

	// Maintain selection of the currently selected session across lobby list updates, if it is still valid.
	bool bCurrentSelectedSessionStillValid{ false };
	for (const FOnlineSessionSearchResult& SearchResult : SearchResults)
	{
		UDkLobbyEntryWidget* LobbyEntryWidget{ CreateWidget<UDkLobbyEntryWidget>(GetOwningPlayer(), LobbyEntryWidgetClass)};
		if (LobbyEntryWidget)
		{
			FString SessionName{ "Name_None" };
			SearchResult.Session.SessionSettings.Get(UDkNetworkStatics::GetSessionNameKey(), SessionName);
			FString SessionIdStr{ SearchResult.GetSessionIdStr() };

			LobbyEntryWidget->InitializeLobbyEntry(SessionName, SessionIdStr);
			LobbyEntryWidget->OnLobbyEntrySelectedDelegate.AddUObject(this, &UDkMainMenuWidget::OnSessionEntrySelected);

			LobbiesScrollBox->AddChild(LobbyEntryWidget);


			if (CurrentlySelectedSessionIdStr == SessionIdStr)
			{
				bCurrentSelectedSessionStillValid = true;
			}
		}
	}

	CurrentlySelectedSessionIdStr = bCurrentSelectedSessionStillValid ? CurrentlySelectedSessionIdStr : "";
	JoinSessionButton->SetIsEnabled(bCurrentSelectedSessionStillValid);
}

void UDkMainMenuWidget::OnLoginButtonClicked()
{
	UE_LOG(LogTemp, Log, TEXT("Login button clicked!"));
	if (DkGameInstance && !DkGameInstance->IsLoggingIn() && !DkGameInstance->IsLoggedIn())
	{
		DkGameInstance->ClientAccountPortalLogin();
		SwitchToWaitingWidget(FText::FromString(TEXT("Logging In")), false);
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
