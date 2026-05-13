#include "Framework/DkGameInstance.h"
#include "Interfaces/OnlineIdentityInterface.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "Network/DkNetworkStatics.h"

void UDkGameInstance::LoadLevelAndListen(TSoftObjectPtr<UWorld> LevelToLoad)
{
	const FName LevelURL{ FName{*FPackageName::ObjectPathToPackageName(LevelToLoad.ToString())} };
	if (LevelURL != "")
	{
		FString TravelStr{ FString::Printf(TEXT("%s?listen?port=%d"), *LevelURL.ToString(), ServerSessionPort) };

		UE_LOG(LogTemp, Warning, TEXT("Traveling to level: %s with URL: %s"), *LevelURL.ToString(), *TravelStr);
		
		GetWorld()->ServerTravel(TravelStr);
	}
}

void UDkGameInstance::StartMatch()
{
	if (GetWorld()->GetNetMode() == ENetMode::NM_DedicatedServer
		|| GetWorld()->GetNetMode() == ENetMode::NM_ListenServer)
	{
		LoadLevelAndListen(GameLevel);
	}
}

void UDkGameInstance::Init()
{
	Super::Init();

	if (GetWorld()->IsEditorWorld())
	{
		return;
	}

	if (UDkNetworkStatics::IsServerSession(this))
	{
		CreateSession();
	}
}

void UDkGameInstance::PlayerJoined(const FUniqueNetIdRepl& UniqueId)
{
	if (WaitForPlayerJoinTimeoutHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(WaitForPlayerJoinTimeoutHandle);
	}

	PlayerRecords.Add(UniqueId);
}

void UDkGameInstance::PlayerLeft(const FUniqueNetIdRepl& UniqueId)
{
	PlayerRecords.Remove(UniqueId);

	if (PlayerRecords.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("All players have left the session: %s, terminating session server"), *ServerSessionName);
		TerminateSessionServer();
	}
}

void UDkGameInstance::CreateSession()
{
	IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() };
	if (SessionPtr)
	{
		ServerSessionName = UDkNetworkStatics::GetSessionNameStr();
		FString SessionSearchId{ UDkNetworkStatics::GetSessionSearchIdStr() };
		ServerSessionPort = UDkNetworkStatics::GetSessionPort();
	
		UE_LOG(LogTemp, Warning, TEXT("&&&&&&&&& Creating session with name: %s, search id: %s, port: %d"), *ServerSessionName, *SessionSearchId, ServerSessionPort);

		FOnlineSessionSettings OnlineSessionSettings{ 
			UDkNetworkStatics::GenerateOnlineSessionSettings(FName{ ServerSessionName }, SessionSearchId, ServerSessionPort)
		};

		SessionPtr->OnCreateSessionCompleteDelegates.RemoveAll(this);
		SessionPtr->OnCreateSessionCompleteDelegates.AddUObject(this, &UDkGameInstance::OnSessionCreated);
		
		if (!SessionPtr->CreateSession(0, FName{ ServerSessionName }, OnlineSessionSettings))
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to create session with name: %s, search id: %s, port: %d"), *ServerSessionName, *SessionSearchId, ServerSessionPort);
			SessionPtr->OnCreateSessionCompleteDelegates.RemoveAll(this);
			TerminateSessionServer();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't find Session Pointer"));
		TerminateSessionServer();
	}
}

void UDkGameInstance::OnSessionCreated(FName SessionName, bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Session created successfully with name: %s"), *SessionName.ToString());
		GetWorld()->GetTimerManager().SetTimer(
			WaitForPlayerJoinTimeoutHandle, this, &UDkGameInstance::OnWaitForPlayerJoinTimeoutReached, WaitForPlayerJoinTimeout
		);
		LoadLevelAndListen(LobbyLevel);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to create session with name: %s"), *SessionName.ToString());
		TerminateSessionServer();
	}

	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
	{
		SessionPtr->OnEndSessionCompleteDelegates.RemoveAll(this);
	}
}

void UDkGameInstance::TerminateSessionServer()
{
	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
	{
		SessionPtr->OnEndSessionCompleteDelegates.RemoveAll(this);
		SessionPtr->OnEndSessionCompleteDelegates.AddUObject(this, &UDkGameInstance::OnEndSessionCompleted);

		if (!SessionPtr->EndSession(FName{ ServerSessionName }))
		{
			FGenericPlatformMisc::RequestExit(false);
		}
	}
	else
	{
		FGenericPlatformMisc::RequestExit(false);
	}
}

void UDkGameInstance::OnEndSessionCompleted(FName SessionName, bool bWasSuccessful)
{
	FGenericPlatformMisc::RequestExit(false);
}

void UDkGameInstance::OnWaitForPlayerJoinTimeoutReached()
{
	UE_LOG(LogTemp, Warning, TEXT("Wait for player join timeout reached for session: %s after %f seconds"), *ServerSessionName, WaitForPlayerJoinTimeout);
	TerminateSessionServer();
}
