#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/IHttpResponse.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"

#include "DkGameInstance.generated.h"

class FOnlineSessionSearch;
class FOnlineSessionSearchResult;

DECLARE_MULTICAST_DELEGATE_ThreeParams(FDkOnLoginCompletedDelegate, bool /*bWasSuccessful*/, const FString& /*PlayerNickname*/, const FString& /*ErrorMessage*/)
DECLARE_MULTICAST_DELEGATE(FDkOnJoinSessionFailedDelegate)
DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnGlobalSessionSearchCompletedDelegate, const TArray<FOnlineSessionSearchResult>& /*SearchResults*/)

/**
 * @brief Central game instance handling login, session creation/search/join flow, and match bootstrapping.
 *
 * @note Need to configure Edit -> Project Settings -> Project - Maps & Modes -> Game Instance Class: Blueprint subclassed from this class.
 */
UCLASS()
class UDkGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	void StartMatch();

	void ReturnToMainMenu();

	virtual void Init() override;

// ----------------------------------------------------------------------------
//								Login System
// ----------------------------------------------------------------------------

public:

	bool IsLoggedIn() const;

	bool IsLoggingIn() const;

	void ClientAccountPortalLogin();

	FDkOnLoginCompletedDelegate OnLoginCompleted;

private:

	void ClientLogin(const FString& LoginType, const FString& Id, const FString& Token);

	void LoginCompleted(int NumOfLocalPlayers, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& ErrorMessage);

	FDelegateHandle LoggingInDelegateHandle;


// ----------------------------------------------------------------------------
//								Session Server
// ----------------------------------------------------------------------------

public:

	void PlayerJoined(const FUniqueNetIdRepl& UniqueId);

	void PlayerLeft(const FUniqueNetIdRepl& UniqueId);

private:

	void CreateSession();

	FString ServerSessionName;

	int ServerSessionPort;

	void OnSessionCreated(FName SessionName, bool bWasSuccessful);

	void TerminateSessionServer();

	void OnEndSessionCompleted(FName SessionName, bool bWasSuccessful);

	FTimerHandle WaitForPlayerJoinTimeoutHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Session")
	float WaitForPlayerJoinTimeout{ 30.f };

	void OnWaitForPlayerJoinTimeoutReached();

	TSet<FUniqueNetIdRepl> PlayerRecords;

// ----------------------------------------------------------------------------
//								Session Client
// ----------------------------------------------------------------------------

public:

	FDkOnJoinSessionFailedDelegate OnJoinSessionFailed;

	FDkOnGlobalSessionSearchCompletedDelegate OnGlobalSessionSearchCompleted;

	void RequestCreateAndJoinSession(const FName& NewSessionName);
	
	void CancelSessionCreation();

	void StartGlobalSessionSearch();

	bool JoinSessionWithId(const FString& SessionIdStr);

private:

	void OnSessionCreationRequestCompleted(
		FHttpRequestPtr  Request, 
		FHttpResponsePtr Response, 
		bool             bWasSuccessful, 
		FGuid            SessionSearchId);

	void OnSearchCreatedSessionCompleted(bool bWasSuccessful);

	void OnSearchGlobalSessionsCompleted(bool bWasSuccessful);

	void OnJoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result, int Port);

	void StartSearchingCreatedSession(const FGuid& SessionSearchId);

	void StopAllSessionSearching();

	void StopSearchingCreatedSession();

	void StopGlobalSessionSearching();

	void JoinSessionWithSearchResult(const FOnlineSessionSearchResult& SearchResult);

	FTimerHandle SearchCreatedSessionTimerHandle;

	FTimerHandle SearchCreatedSessionTimeoutHandle;

	FTimerHandle GlobalSessionSearchTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float SearchCreatedSessionInterval{ 1.f };

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float SearchCreatedSessionTimeoutDuration{ 30.f };

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float GlobalSessionSearchInterval{ 2.f };

	void SearchCreatedSession(FGuid SessionSearchId);

	void SearchGlobalSessions();

	void OnSearchCreatedSessionTimeoutReached();

	TSharedPtr<FOnlineSessionSearch> SessionSearch;

// ----------------------------------------------------------------------------

private:

	/** @brief The main menu level to load when the game starts. */
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> MainMenuLevel;

	/** @brief The lobby level to load when the player starts a match. */
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> LobbyLevel;

	/** @brief The game level to load when the match starts. */
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> GameLevel;

	/** @brief Loads the specified level and listens for incoming connections. */
	void LoadLevelAndListen(TSoftObjectPtr<UWorld> LevelToLoad);

};
