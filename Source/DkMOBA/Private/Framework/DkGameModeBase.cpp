#include "Framework/DkGameModeBase.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"

APlayerController* ADkGameModeBase::SpawnPlayerController(ENetRole InRemoteRole, const FString& Options)
{
	APlayerController* NewPlayerController{ Super::SpawnPlayerController(InRemoteRole, Options) };
	IGenericTeamAgentInterface* NewTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(NewPlayerController) };
	FGenericTeamId TeamIDForPlayer{ GetTeamIDForPlayer(NewPlayerController) };

	if (NewTeamAgentInterface)
	{
		NewTeamAgentInterface->SetGenericTeamId(TeamIDForPlayer);
	}

	NewPlayerController->StartSpot = FindNextStartSpotForTeam(TeamIDForPlayer);

	return NewPlayerController;
}

FGenericTeamId ADkGameModeBase::GetTeamIDForPlayer(const APlayerController* PlayerController) const
{
	static int PlayerCount = 0;
	++PlayerCount;

	return FGenericTeamId(PlayerCount % 2); // Simple logic to assign players to two teams based on player count
}

TObjectPtr<AActor> ADkGameModeBase::FindNextStartSpotForTeam(const FGenericTeamId& TeamID) const
{
	const FName* StartSpotTagName{ TeamIDToStartSpotMap.Find(TeamID) };
	if (!StartSpotTagName)
	{
		return nullptr; // No start spot configured for this team ID
	}

	UWorld* World{ GetWorld() };

	for (TActorIterator<APlayerStart> Iter(World); Iter; ++Iter)
	{
		if (Iter->PlayerStartTag == *StartSpotTagName)
		{
			Iter->PlayerStartTag = FName{ "Taken" }; // Mark this start spot as taken to prevent other players from spawning here
			return *Iter; // Found a matching start spot for the team
		}
	}

	return nullptr; // No available start spot found for the team
}
