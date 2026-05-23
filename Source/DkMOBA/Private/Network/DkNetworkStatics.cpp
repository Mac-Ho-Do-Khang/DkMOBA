#include "Network/DkNetworkStatics.h"
#include "OnlineSessionSettings.h"

uint8 UDkNetworkStatics::GetPlayerCountPerTeam()
{
	return 3;
}

bool UDkNetworkStatics::IsServerSession(const UObject* WorldContextObject)
{
	return WorldContextObject->GetWorld()->GetNetMode() == ENetMode::NM_DedicatedServer;
}

FString UDkNetworkStatics::GetCommandLineArgsAsString(const FName& ParamName)
{
	FString OutValue;
	FString CommandLineArg{ FString::Printf(TEXT("%s="), *(ParamName.ToString())) };
	FParse::Value(FCommandLine::Get(), *CommandLineArg, OutValue);
	return OutValue;
}

int UDkNetworkStatics::GetCommandLineArgsAsInt(const FName& ParamName)
{
	int OutValue{ 0 };
	FString CommandLineArg{ FString::Printf(TEXT("%s="), *(ParamName.ToString())) };
	FParse::Value(FCommandLine::Get(), *CommandLineArg, OutValue);
	return OutValue;
}

FString UDkNetworkStatics::GetSessionNameStr()
{
	return GetCommandLineArgsAsString(GetSessionNameKey());
}

FName UDkNetworkStatics::GetSessionNameKey()
{
	return FName{"SESSION_NAME"};
}

FString UDkNetworkStatics::GetSessionSearchIdStr()
{
	return GetCommandLineArgsAsString(GetSessionSearchIdKey());
}

FName UDkNetworkStatics::GetSessionSearchIdKey()
{
	return FName{ "SESSION_SEARCH_ID" };
}

int UDkNetworkStatics::GetSessionPort()
{
	return GetCommandLineArgsAsInt(GetPortKey());
}

FName UDkNetworkStatics::GetPortKey()
{
	return FName{ "PORT" };
}

IOnlineSessionPtr UDkNetworkStatics::GetSessionPtr()
{
	IOnlineSubsystem* OnlineSubsystem{ IOnlineSubsystem::Get() };
	return OnlineSubsystem ? OnlineSubsystem->GetSessionInterface() : nullptr;
}

IOnlineIdentityPtr UDkNetworkStatics::GetIdentityPtr()
{
	IOnlineSubsystem* OnlineSubsystem{ IOnlineSubsystem::Get() };
	return OnlineSubsystem ? OnlineSubsystem->GetIdentityInterface() : nullptr;
}

FOnlineSessionSettings UDkNetworkStatics::GenerateOnlineSessionSettings(const FName& SessionName, const FString& SessionSearchId, int Port)
{
	FOnlineSessionSettings OnlineSessionSettings;

	OnlineSessionSettings.bIsLANMatch = false; // Our game is online, not LAN
	OnlineSessionSettings.NumPublicConnections = GetPlayerCountPerTeam() * 2;
	OnlineSessionSettings.bShouldAdvertise = true; // We want the session to be visible to other players searching for sessions

	// Proceed with our own matchmaking and lobby system, so we don't need the presence features of the online subsystem
	OnlineSessionSettings.bUsesPresence = false;
	OnlineSessionSettings.bAllowJoinViaPresence = false;
	OnlineSessionSettings.bAllowJoinViaPresenceFriendsOnly = false;
	OnlineSessionSettings.bAllowInvites = true;
	
	// We don't want to allow join in progress as our game doesn't support it
	OnlineSessionSettings.bAllowJoinInProgress = false;

	// We don't use lobbies (in the definition of the online subsystem) for our game, as we have our own lobby system, 
	// but if we did, we would want to use the voice chat features of the online subsystem for our lobby chat
	OnlineSessionSettings.bUseLobbiesIfAvailable = false;
	OnlineSessionSettings.bUseLobbiesVoiceChatIfAvailable = false;

	// We want to gather stats for our sessions, even though not used by our game (yet)
	OnlineSessionSettings.bUsesStats = true;

	// Custom settings (key-value pairs) that we want to be associated with our session
	OnlineSessionSettings.Set(GetSessionNameKey(), SessionName.ToString(), EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	OnlineSessionSettings.Set(GetSessionSearchIdKey(), SessionSearchId, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	OnlineSessionSettings.Set(GetPortKey(), Port, EOnlineDataAdvertisementType::ViaOnlineServiceAndPing);
	
	return OnlineSessionSettings;
}

FName UDkNetworkStatics::GetCoordinatorURLKey()
{
	return FName{ "COORDINATOR_URL" };
}

FString UDkNetworkStatics::GetCoordinatorURL()
{
	FString CoordinatorURL{ GetCommandLineArgsAsString(GetCoordinatorURLKey()) };
	if (CoordinatorURL != "")
	{
		return CoordinatorURL;
	}
	else
	{
		return GetDefaultCoordinatorURL();
	}
}

FString UDkNetworkStatics::GetDefaultCoordinatorURL()
{
	FString CoordinatorURL{ "" };
	GConfig->GetString(TEXT("DkMOBA.Net"), TEXT("CoordinatorURL"), CoordinatorURL, GGameIni);
	UE_LOG(LogTemp, Warning, TEXT("Using default coordinator URL from config: %s"), *CoordinatorURL);

	return CoordinatorURL;
}

FString UDkNetworkStatics::GetTestingURL()
{
	FString TestingURL{ GetCommandLineArgsAsString(GetTestingURLKey()) };
	UE_LOG(LogTemp, Warning, TEXT("Using testing URL: %s"), *TestingURL);
	return TestingURL;
}

FName UDkNetworkStatics::GetTestingURLKey()
{
	return FName{ "TESTING_URL" };
}

void UDkNetworkStatics::ReplacePort(FString& OutURL, int NewPort)
{
	FURL URL{ nullptr, *OutURL, ETravelType::TRAVEL_Absolute };
	URL.Port = NewPort;
	OutURL = URL.ToString();
}
