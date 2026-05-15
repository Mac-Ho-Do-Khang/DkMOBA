#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Interfaces/IHttpResponse.h"
#include "Interfaces/IHttpRequest.h"

#include "DkGameInstance.generated.h"

DECLARE_MULTICAST_DELEGATE_ThreeParams(FDkOnLoginCompletedDelegate, bool /*bWasSuccessful*/, const FString& /*PlayerNickname*/, const FString& /*ErrorMessage*/)

/**
 * @note Need to configure Edit -> Project Settings -> Project - Maps & Modes -> Game Instance Class: Blueprint subclassed from this class.
 */
UCLASS()
class UDkGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	void StartMatch();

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
	float WaitForPlayerJoinTimeout{ 60.f };

	void OnWaitForPlayerJoinTimeoutReached();

	TSet<FUniqueNetIdRepl> PlayerRecords;

// ----------------------------------------------------------------------------
//								Session Client
// ----------------------------------------------------------------------------

public:

	void RequestCreateAndJoinSession(const FName& NewSessionName);
	
	void CancelSessionCreation();

private:

	void OnSessionCreationRequestCompleted(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful, FGuid SessionSearchId);

	void StartSearchingCreatedSession(const FGuid& SessionSearchId);

	void StopAllSessionSearching();

	void StopSearchingCreatedSession();

	void StopGlobalSessionSearching();

	FTimerHandle SearchCreatedSessionTimerHandle;

	FTimerHandle SearchCreatedSessionTimeoutHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float SearchCreatedSessionInterval{ 1.f };

	UPROPERTY(EditDefaultsOnly, Category = "Session Search")
	float SearchCreatedSessionTimeoutDuration{ 60.f };

	void SearchCreatedSession(FGuid SessionSearchId);

	void OnSearchCreatedSessionTimeoutReached();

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
