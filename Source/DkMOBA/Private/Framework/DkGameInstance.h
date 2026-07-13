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
class UDkMenuAudioData;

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

	/** @brief Transitions to the game level to start the match. */
	void StartMatch();

	/** @brief Ends the current session and returns to the main menu level. */
	void ReturnToMainMenu();

	/** @brief Overrides the base implementation to bind session and login delegates. */
	virtual void Init() override;

// ----------------------------------------------------------------------------
//								Login System
// ----------------------------------------------------------------------------

public:

	/** @brief Returns whether the local player is currently logged in to the online subsystem. */
	bool IsLoggedIn() const;

	/** @brief Returns whether a login request is currently in progress. */
	bool IsLoggingIn() const;

	/** @brief Initiates the account portal login flow for the local player. */
	void ClientAccountPortalLogin();

	FDkOnLoginCompletedDelegate OnLoginCompleted;

private:

	/** @brief Initiates a login request with the specified type and credentials. */
	void ClientLogin(const FString& LoginType, const FString& Id, const FString& Token);

	/** @brief Callback for when the online subsystem login process completes. */
	void LoginCompleted(int NumOfLocalPlayers, bool bWasSuccessful, const FUniqueNetId& UserId, const FString& ErrorMessage);

	/** @brief Handle for the login-completion delegate binding, used for cleanup. */
	FDelegateHandle LoggingInDelegateHandle;


// ----------------------------------------------------------------------------
//								Session Server
// ----------------------------------------------------------------------------

public:

	/** @brief Called when a player successfully joins the active session. */
	void PlayerJoined(const FUniqueNetIdRepl& UniqueId);

	/** @brief Called when a player leaves the active session. */
	void PlayerLeft(const FUniqueNetIdRepl& UniqueId);

private:

	/** @brief Creates a new online session on the server side. */
	void CreateSession();

	/** @brief The name of the session hosted by this server instance. */
	FString ServerSessionName;

	/** @brief The port on which the server session is hosted. */
	int ServerSessionPort;

	/** @brief Callback for when the server-side session creation completes. */
	void OnSessionCreated(FName SessionName, bool bWasSuccessful);

	/** @brief Ends and destroys the current server session. */
	void TerminateSessionServer();

	/** @brief Callback for when the session end process completes. */
	void OnEndSessionCompleted(FName SessionName, bool bWasSuccessful);

	/** @brief Timer handle for the window during which the server waits for players to join before timing out. */
	FTimerHandle WaitForPlayerJoinTimeoutHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Session")
	float WaitForPlayerJoinTimeout{ 30.f };

	/** @brief Called when no players join within the timeout window, triggering session cleanup. */
	void OnWaitForPlayerJoinTimeoutReached();

	/** @brief Tracks the unique net IDs of all players currently recorded in the session. */
	TSet<FUniqueNetIdRepl> PlayerRecords;

// ----------------------------------------------------------------------------
//								Session Client
// ----------------------------------------------------------------------------

public:

	FDkOnJoinSessionFailedDelegate OnJoinSessionFailed;

	FDkOnGlobalSessionSearchCompletedDelegate OnGlobalSessionSearchCompleted;

	/** @brief Requests the backend to create a new session with the given name and then joins it. */
	void RequestCreateAndJoinSession(const FName& NewSessionName);

	/** @brief Cancels a pending session creation request. */
	void CancelSessionCreation();

	/** @brief Begins polling for publicly available sessions. */
	void StartGlobalSessionSearch();

	/** @brief Attempts to join the session identified by the given session ID string. */
	bool JoinSessionWithId(const FString& SessionIdStr);

private:

	/** @brief HTTP callback for when the backend session creation request completes. */
	void OnSessionCreationRequestCompleted(
		FHttpRequestPtr  Request,
		FHttpResponsePtr Response,
		bool             bWasSuccessful,
		FGuid            SessionSearchId);

	/** @brief Callback for when the search for the newly created session completes. */
	void OnSearchCreatedSessionCompleted(bool bWasSuccessful);

	/** @brief Callback for when the global session search completes. */
	void OnSearchGlobalSessionsCompleted(bool bWasSuccessful);

	/** @brief Callback for when the join-session process completes. */
	void OnJoinSessionCompleted(FName SessionName, EOnJoinSessionCompleteResult::Type Result, int Port);

	/** @brief Starts periodic polling to find the session created by the backend, identified by the given GUID. */
	void StartSearchingCreatedSession(const FGuid& SessionSearchId);

	/** @brief Stops all ongoing session search timers. */
	void StopAllSessionSearching();

	/** @brief Stops the periodic polling timer for the created session. */
	void StopSearchingCreatedSession();

	/** @brief Stops the periodic polling timer for the global session search. */
	void StopGlobalSessionSearching();

	/** @brief Joins the session described by the given search result. */
	void JoinSessionWithSearchResult(const FOnlineSessionSearchResult& SearchResult);

	/** @brief Timer handle for the periodic polling of the created session. */
	FTimerHandle SearchCreatedSessionTimerHandle;

	/** @brief Timer handle for the created-session search timeout. */
	FTimerHandle SearchCreatedSessionTimeoutHandle;

	/** @brief Timer handle for the global session search polling. */
	FTimerHandle GlobalSessionSearchTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float SearchCreatedSessionInterval{ 1.f };

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float SearchCreatedSessionTimeoutDuration{ 30.f };

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float GlobalSessionSearchInterval{ 2.f };

	/** @brief Performs a single search attempt for the session identified by the given GUID. */
	void SearchCreatedSession(FGuid SessionSearchId);

	/** @brief Performs a single search for all available public sessions. */
	void SearchGlobalSessions();

	/** @brief Called when searching for the newly created session times out without finding it. */
	void OnSearchCreatedSessionTimeoutReached();

	/** @brief The active session search object used by online session queries. */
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

// ----------------------------------------------------------------------------
//								Audio
// ----------------------------------------------------------------------------

public:

	/** @brief Returns the central table of per-menu audio behavior, or null if not assigned. */
	UDkMenuAudioData* GetMenuAudioData() const { return MenuAudioData; }

private:

	/** @brief Central table of per-menu audio behavior (duck / own track / one-shot cue), looked up by each menu's own tag. */
	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	UDkMenuAudioData* MenuAudioData;

};
