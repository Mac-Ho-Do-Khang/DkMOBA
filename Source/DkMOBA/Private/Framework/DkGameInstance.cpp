#include "Framework/DkGameInstance.h"
#include "HttpModule.h"
#include "Interfaces/OnlineIdentityInterface.h"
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

void UDkGameInstance::ReturnToMainMenu()
{
	if (MainMenuLevel.IsNull())
	{
		return;
	}

	const FString LevelURL{ FPackageName::ObjectPathToPackageName(MainMenuLevel.ToString()) };
	GetFirstLocalPlayerController(GetWorld())->ClientTravel(LevelURL, ETravelType::TRAVEL_Absolute);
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

bool UDkGameInstance::IsLoggedIn() const
{
	if (IOnlineIdentityPtr IdentityPtr{ UDkNetworkStatics::GetIdentityPtr() })
	{
		return IdentityPtr->GetLoginStatus(0) == ELoginStatus::LoggedIn;
	}

	return false;
}

bool UDkGameInstance::IsLoggingIn() const
{
	return LoggingInDelegateHandle.IsValid();
}

void UDkGameInstance::ClientAccountPortalLogin()
{
	ClientLogin("AccountPortal", "", "");
}

void UDkGameInstance::ClientLogin(const FString& LoginType, const FString& Id, const FString& Token)
{
	if (IOnlineIdentityPtr IdentityPtr{ UDkNetworkStatics::GetIdentityPtr() })
	{
		if (LoggingInDelegateHandle.IsValid())
		{
			IdentityPtr->OnLoginCompleteDelegates->Remove(LoggingInDelegateHandle);
			LoggingInDelegateHandle.Reset();
		}

		LoggingInDelegateHandle = IdentityPtr->OnLoginCompleteDelegates->AddUObject(this, &UDkGameInstance::LoginCompleted);

		if (!IdentityPtr->Login(0, FOnlineAccountCredentials{ LoginType, Id, Token }))
		{
			UE_LOG(LogTemp, Warning, TEXT("Failed to start login process for LoginType: %s, Id: %s"), *LoginType, *Id);
			if (LoggingInDelegateHandle.IsValid())
			{
				IdentityPtr->OnLoginCompleteDelegates->Remove(LoggingInDelegateHandle);
				LoggingInDelegateHandle.Reset();
			}
			OnLoginCompleted.Broadcast(false, "", "Failed to start login process");
		}
	}
}

void UDkGameInstance::LoginCompleted(int NumOfLocalPlayers, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& ErrorMessage)
{
	if (IOnlineIdentityPtr IdentityPtr{ UDkNetworkStatics::GetIdentityPtr() })
	{
		if (LoggingInDelegateHandle.IsValid())
		{
			IdentityPtr->OnLoginCompleteDelegates->Remove(LoggingInDelegateHandle);
			LoggingInDelegateHandle.Reset();
		}

		FString PlayerNickName{ "" };
		if (bWasSuccessful)
		{
			PlayerNickName = IdentityPtr->GetPlayerNickname(UserId);
			UE_LOG(LogTemp, Warning, TEXT("Login completed successfully for user: %s with nickname: %s"), *UserId.ToString(), *PlayerNickName);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Login failed for user: %s with error: %s"), *UserId.ToString(), *ErrorMessage);
		}

		OnLoginCompleted.Broadcast(bWasSuccessful, PlayerNickName, ErrorMessage);
	}
	else
	{
		OnLoginCompleted.Broadcast(false, "", "Can't find Identity Pointer");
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
	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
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
		SessionPtr->OnCreateSessionCompleteDelegates.RemoveAll(this);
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

void UDkGameInstance::RequestCreateAndJoinSession(const FName& NewSessionName)
{
	UE_LOG(LogTemp, Warning, TEXT("Requesting to create and join session with name: %s"), *(NewSessionName.ToString()));

	FHttpRequestRef Request{ FHttpModule::Get().CreateRequest() };
	FGuid SessionSearchId{ FGuid::NewGuid() };
	FString CoordinatorURL{ UDkNetworkStatics::GetCoordinatorURL() };

	FString URL{ FString::Printf(TEXT("%s/Sessions"), *CoordinatorURL) };
	UE_LOG(LogTemp, Warning, TEXT("Sending request to coordinator at URL: %s to create session with name: %s and search id: %s"), *URL, *(NewSessionName.ToString()), *SessionSearchId.ToString());

	Request->SetURL(URL);
	Request->SetVerb("POST");
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));

	TSharedPtr<FJsonObject> JsonObject{ MakeShareable(new FJsonObject()) };
	JsonObject->SetStringField(UDkNetworkStatics::GetSessionNameKey().ToString(), NewSessionName.ToString());
	JsonObject->SetStringField(UDkNetworkStatics::GetSessionSearchIdKey().ToString(), SessionSearchId.ToString());

	FString RequestBody;
	TSharedRef<TJsonWriter<>> Writer{ TJsonWriterFactory<>::Create(&RequestBody) };
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	Request->SetContentAsString(RequestBody);
	Request->OnProcessRequestComplete().BindUObject(this, &UDkGameInstance::OnSessionCreationRequestCompleted, SessionSearchId);
	if (!Request->ProcessRequest())
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to send session creation request to coordinator for session with name: %s and search id: %s"), *(NewSessionName.ToString()), *SessionSearchId.ToString());
	}
}

void UDkGameInstance::CancelSessionCreation()
{
	UE_LOG(LogTemp, Warning, TEXT("Requesting to cancel session creation for session with name: %s"), *(ServerSessionName));

	StopAllSessionSearching();

	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
	{
		SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
		SessionPtr->OnJoinSessionCompleteDelegates.RemoveAll(this);
	}

	StartGlobalSessionSearch();
}

void UDkGameInstance::StartGlobalSessionSearch()
{
	UE_LOG(LogTemp, Warning, TEXT("Starting global session search"));

	GetWorld()->GetTimerManager().SetTimer(
		GlobalSessionSearchTimerHandle, 
		this, 
		&UDkGameInstance::SearchGlobalSessions, 
		GlobalSessionSearchInterval, 
		true
	);
}

void UDkGameInstance::OnSessionCreationRequestCompleted(
	FHttpRequestPtr  Request, 
	FHttpResponsePtr Response, 
	bool             bWasSuccessful, 
	FGuid            SessionSearchId)
{
	if (!bWasSuccessful)
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to receive response from coordinator for session creation request with search id: %s"), *SessionSearchId.ToString());
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Received response from coordinator for session creation request with search id: %s"), *SessionSearchId.ToString());
	
	int32 ResponseCode{ Response->GetResponseCode() };
	if (ResponseCode != 200)
	{
		UE_LOG(LogTemp, Warning, TEXT("Received non-success response code: %d with search id: %s"), ResponseCode, *SessionSearchId.ToString());
		return;
	}

	FString ResponseContent{ Response->GetContentAsString() };
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader{ TJsonReaderFactory<>::Create(ResponseContent) };
	int32 Port{ 0 };
	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		Port = JsonObject->GetIntegerField(*(UDkNetworkStatics::GetPortKey().ToString()));
	}
	UE_LOG(LogTemp, Warning, TEXT("Session creation request with search id: %s completed successfully with port: %d"), *SessionSearchId.ToString(), Port);

	StartSearchingCreatedSession(SessionSearchId);
}

void UDkGameInstance::OnSearchCreatedSessionCompleted(bool bWasSuccessful)
{
	if (!bWasSuccessful || SessionSearch->SearchResults.Num() == 0)
	{
		return;
	}

	StopSearchingCreatedSession();
	JoinSessionWithSearchResult(SessionSearch->SearchResults[0]);
}

void UDkGameInstance::OnSearchGlobalSessionsCompleted(bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		OnGlobalSessionSearchCompleted.Broadcast(SessionSearch->SearchResults);

		for (const FOnlineSessionSearchResult& SearchResult : SessionSearch->SearchResults)
		{
			FString SessionName{ "Name_None" };
			SearchResult.Session.SessionSettings.Get<FString>(UDkNetworkStatics::GetSessionNameKey(), SessionName);
			UE_LOG(LogTemp, Warning, TEXT("Found session with name: %s and search result: %s"), *SessionName, *SearchResult.GetSessionIdStr());
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to search for global sessions"));
	}

	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
	{
		SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
	}
}

void UDkGameInstance::OnJoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result, int Port)
{
	IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() };
	if (!SessionPtr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't find Session Pointer to complete joining session with name: %s on port: %d"), *SessionName.ToString(), Port);
		OnJoinSessionFailed.Broadcast();
		return;
	}

	if (Result == EOnJoinSessionCompleteResult::Success)
	{
		StopAllSessionSearching();

		UE_LOG(LogTemp, Warning, TEXT("Successfully joined session with name: %s on port: %d"), *SessionName.ToString(), Port);

		FString TravelURL{ "" };
		SessionPtr->GetResolvedConnectString(SessionName, TravelURL);

		FString TestingURL{ UDkNetworkStatics::GetTestingURL() };
		if (!TestingURL.IsEmpty())
		{
			TravelURL = TestingURL;
		}
		UDkNetworkStatics::ReplacePort(TravelURL, Port);

		UE_LOG(LogTemp, Warning, TEXT("Traveling to session with URL: %s"), *TravelURL);

		GetFirstLocalPlayerController(GetWorld())->ClientTravel(TravelURL, ETravelType::TRAVEL_Absolute);
	}
	else
	{
		OnJoinSessionFailed.Broadcast();
	}

	SessionPtr->OnJoinSessionCompleteDelegates.RemoveAll(this);
}

void UDkGameInstance::StartSearchingCreatedSession(const FGuid& SessionSearchId)
{
	if (!SessionSearchId.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid session search id: %s provided to start finding created session"), *SessionSearchId.ToString());
		return;
	}

	StopAllSessionSearching();

	UE_LOG(LogTemp, Warning, TEXT("Starting to search for created session with search id: %s"), *SessionSearchId.ToString());

	// Periodically search for the created session
	GetWorld()->GetTimerManager().SetTimer(
		SearchCreatedSessionTimerHandle, 
		FTimerDelegate::CreateUObject(this, &UDkGameInstance::SearchCreatedSession, SessionSearchId), 
		SearchCreatedSessionInterval, 
		true
	);

	// Set a timeout for searching for the created session
	GetWorld()->GetTimerManager().SetTimer(
		SearchCreatedSessionTimeoutHandle, 
		this, 
		&UDkGameInstance::OnSearchCreatedSessionTimeoutReached, 
		SearchCreatedSessionTimeoutDuration
	);
}

void UDkGameInstance::StopAllSessionSearching()
{
	UE_LOG(LogTemp, Warning, TEXT("Stopping all session searching"));
	StopSearchingCreatedSession();
	StopGlobalSessionSearching();
}

void UDkGameInstance::StopSearchingCreatedSession()
{
	UE_LOG(LogTemp, Warning, TEXT("Stopping searching for created session"));

	GetWorld()->GetTimerManager().ClearTimer(SearchCreatedSessionTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(SearchCreatedSessionTimeoutHandle);

	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
	{
		SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
		SessionPtr->OnJoinSessionCompleteDelegates.RemoveAll(this);
	}
}

void UDkGameInstance::StopGlobalSessionSearching()
{
	UE_LOG(LogTemp, Warning, TEXT("Stopping global session searching"));

	if (GlobalSessionSearchTimerHandle.IsValid())
	{
		GetWorld()->GetTimerManager().ClearTimer(GlobalSessionSearchTimerHandle);
	}

	if (IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() })
	{
		SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
	}
}

void UDkGameInstance::JoinSessionWithSearchResult(const FOnlineSessionSearchResult& SearchResult)
{
	UE_LOG(LogTemp, Warning, TEXT("Joining session with search result: %s"), *SearchResult.GetSessionIdStr());

	IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() };
	if(!SessionPtr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't find Session Pointer to join session with search result: %s"), *SearchResult.GetSessionIdStr());
		return;
	}

	FString SessionName{ "" };
	SearchResult.Session.SessionSettings.Get<FString>(UDkNetworkStatics::GetSessionNameKey(), SessionName);

	const FOnlineSessionSetting* PortSetting{
		SearchResult.Session.SessionSettings.Settings.Find(UDkNetworkStatics::GetPortKey()) 
	};
	int64 Port{ 7777 };
	PortSetting->Data.GetValue(Port);

	UE_LOG(LogTemp, Warning, TEXT("Joining session with name: %s on port: %lld"), *SessionName, Port);

	SessionPtr->OnJoinSessionCompleteDelegates.RemoveAll(this);
	SessionPtr->OnJoinSessionCompleteDelegates.AddUObject(this, &UDkGameInstance::OnJoinSessionCompleted, (int)Port);
	if (!SessionPtr->JoinSession(0, FName{ *SessionName }, SearchResult))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to join session with name: %s on port: %lld"), *SessionName, Port);
		SessionPtr->OnJoinSessionCompleteDelegates.RemoveAll(this);
		OnJoinSessionFailed.Broadcast();
	}
}

bool UDkGameInstance::JoinSessionWithId(const FString& SessionIdStr)
{
	if (SessionSearch.IsValid())
	{
		const FOnlineSessionSearchResult* SessionSearchResult{
			SessionSearch->SearchResults.FindByPredicate(
				[=](const FOnlineSessionSearchResult& SearchResult)
				{
					return SearchResult.GetSessionIdStr() == SessionIdStr;
				}
			)
		};

		if (SessionSearchResult)
		{
			JoinSessionWithSearchResult(*SessionSearchResult);
			return true;
		}
	}

	return false;
}

void UDkGameInstance::SearchCreatedSession(FGuid SessionSearchId)
{
	UE_LOG(LogTemp, Warning, TEXT("Searching for created session with search id: %s"), *SessionSearchId.ToString());

	IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() };
	if (!SessionPtr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't find Session Pointer to search for created session with search id: %s"), *SessionSearchId.ToString());
		return;
	}

	SessionSearch = MakeShareable(new FOnlineSessionSearch);
	if (!SessionSearch.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to create session search object to search for created session with search id: %s"), *SessionSearchId.ToString());
		return;
	}

	SessionSearch->bIsLanQuery = false;
	SessionSearch->MaxSearchResults = 1;
	SessionSearch->QuerySettings.Set(UDkNetworkStatics::GetSessionSearchIdKey(), SessionSearchId.ToString(), EOnlineComparisonOp::Equals);

	SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
	SessionPtr->OnFindSessionsCompleteDelegates.AddUObject(this, &UDkGameInstance::OnSearchCreatedSessionCompleted);
	if (!SessionPtr->FindSessions(0, SessionSearch.ToSharedRef()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to start searching for created session with search id: %s"), *SessionSearchId.ToString());
		SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
	}
}

void UDkGameInstance::SearchGlobalSessions()
{
	UE_LOG(LogTemp, Warning, TEXT("Searching for global sessions"));

	IOnlineSessionPtr SessionPtr{ UDkNetworkStatics::GetSessionPtr() };
	if (!SessionPtr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Can't find Session Pointer to search for global sessions"));
		return;
	}

	SessionSearch = MakeShareable(new FOnlineSessionSearch);
	SessionSearch->bIsLanQuery = false;
	SessionSearch->MaxSearchResults = 20;

	SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
	SessionPtr->OnFindSessionsCompleteDelegates.AddUObject(this, &UDkGameInstance::OnSearchGlobalSessionsCompleted);
	if (!SessionPtr->FindSessions(0, SessionSearch.ToSharedRef()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to start searching for global sessions"));
		SessionPtr->OnFindSessionsCompleteDelegates.RemoveAll(this);
	}
}

void UDkGameInstance::OnSearchCreatedSessionTimeoutReached()
{
	UE_LOG(LogTemp, Warning, TEXT("Search session timed out after %f seconds"), SearchCreatedSessionTimeoutDuration);
	StopSearchingCreatedSession();
}
