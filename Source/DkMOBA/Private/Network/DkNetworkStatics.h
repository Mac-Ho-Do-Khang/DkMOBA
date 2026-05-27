#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "OnlineSubsystem.h"

#include "DkNetworkStatics.generated.h"

/**
 * @brief Blueprint/network utility library for session settings, command-line args, and coordinator endpoints.
 */
UCLASS()
class UDkNetworkStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** 
	 * @brief Returns the number of players per team in the game.
	 * 
	 * This is used to determine how many player slots to show in the lobby and how many players to expect in the game.
	 */
	static uint8 GetPlayerCountPerTeam();

	/** @brief Returns `true` if the current session is a server session. */
	static bool IsServerSession(const UObject* WorldContextObject);

	/** @brief Returns the command line arguments as a string for the specified parameter name. */
	static FString GetCommandLineArgsAsString(const FName& ParamName);

	/** @brief Returns the command line arguments as an integer for the specified parameter name. */
	static int GetCommandLineArgsAsInt(const FName& ParamName);

	/** @brief Returns the session name as a string for command line arguments. */
	static FString GetSessionNameStr();

	/** @brief Returns the session name key used for command line arguments. */
	static FName GetSessionNameKey();

	/** @brief Returns the session search ID as a string for command line arguments. */
	static FString GetSessionSearchIdStr();

	/** @brief Returns the session search ID key used for command line arguments. */
	static FName GetSessionSearchIdKey();

	/** @brief Returns the session port as an integer for command line arguments. */
	static int GetSessionPort();

	/** @brief Returns the session port key used for command line arguments. */
	static FName GetPortKey();

	static IOnlineSessionPtr GetSessionPtr();

	static IOnlineIdentityPtr GetIdentityPtr();

	static FOnlineSessionSettings GenerateOnlineSessionSettings(const FName& SessionName, const FString& SessionSearchId, int Port);

	/** @brief Returns the coordinator URL key used for command line arguments. */
	static FName GetCoordinatorURLKey();

	/** @brief Returns the coordinator URL as a string for command line arguments. */
	static FString GetCoordinatorURL();

	/** @brief Returns the default coordinator URL if none is passed in command line arguments. */
	static FString GetDefaultCoordinatorURL();

	/** @brief Returns the testing URL for local testing purposes. */
	static FString GetTestingURL();

	/** @brief Returns the testing URL key used for command line arguments. */
	static FName GetTestingURLKey();
	
	/** @brief Replaces the port in the given URL with the specified new port. */
	static void ReplacePort(FString& OutURL, int NewPort);
};
