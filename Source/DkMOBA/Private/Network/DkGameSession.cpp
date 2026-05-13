#include "Network/DkGameSession.h"
#include "Framework/DkGameInstance.h"

bool ADkGameSession::ProcessAutoLogin()
{
	return true;
}

void ADkGameSession::RegisterPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId, bool bWasFromInvite)
{
	Super::RegisterPlayer(NewPlayer, UniqueId, bWasFromInvite);

	if (UDkGameInstance * GameInstance{ GetGameInstance<UDkGameInstance>() })
	{
		GameInstance->PlayerJoined(UniqueId);
	}
}

void ADkGameSession::UnregisterPlayer(FName FromSessionName, const FUniqueNetIdRepl& UniqueId)
{
	Super::UnregisterPlayer(FromSessionName, UniqueId);

	if (UDkGameInstance * GameInstance{ GetGameInstance<UDkGameInstance>() })
	{
		GameInstance->PlayerLeft(UniqueId);
	}
}
