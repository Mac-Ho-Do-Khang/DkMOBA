#include "Player/DkPlayerInformationTypes.h"
#include "GameFramework/PlayerState.h"
#include "Network/DkNetworkStatics.h"

FDkPlayerSelectionInformation::FDkPlayerSelectionInformation()
	: PlayerSlot{ GetInvalidSlot() }, PlayerId{ FUniqueNetIdRepl::Invalid() }, PlayerName{}, CharacterDefinition{}
{
}

FDkPlayerSelectionInformation::FDkPlayerSelectionInformation(uint8 InSlot, const APlayerState* InPlayerState)
	: PlayerSlot{ InSlot }, CharacterDefinition{}
{
	if (InPlayerState)
	{
		PlayerId = InPlayerState->GetUniqueId();
		PlayerName = InPlayerState->GetPlayerName();
	}
}

bool FDkPlayerSelectionInformation::IsValid() const
{
#if WITH_EDITOR
	return true;
#else
	if (!PlayerId.IsValid())
	{
		return false;
	}

	if (PlayerSlot == GetInvalidSlot())
	{
		return false;
	}

	if (PlayerSlot >= UDkNetworkStatics::GetPlayerCountPerTeam() * 2)
	{
		return false;
	}

	return true;
#endif
}

bool FDkPlayerSelectionInformation::IsForPlayer(const APlayerState* InPlayerState) const
{
	if (!InPlayerState)
	{
		return false;
	}

#if WITH_EDITOR
	// In editor builds, the player id can be invalid, so we check the player name instead.
	return InPlayerState->GetPlayerName() == PlayerName;
#else
	return InPlayerState->GetUniqueId() == GetPlayerId();
#endif
}
