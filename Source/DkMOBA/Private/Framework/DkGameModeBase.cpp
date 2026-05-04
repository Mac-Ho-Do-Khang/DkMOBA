#include "Framework/DkGameModeBase.h"
#include "EngineUtils.h"
#include "Framework/DkStormCore.h"
#include "GameFramework/PlayerStart.h"
#include "Player/DkPlayerControllerBase.h"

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

void ADkGameModeBase::StartPlay()
{
	Super::StartPlay();

	ADkStormCore* StormCore{ GetStormCore() };
	if (StormCore)
	{
		StormCore->OnGoalReached.AddUObject(this, &ADkGameModeBase::OnGameOver);
	}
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

ADkStormCore* ADkGameModeBase::GetStormCore() const
{
	UWorld* World{ GetWorld() };
	if (World)
	{
		for (TActorIterator<ADkStormCore> Iter(World); Iter; ++Iter)
		{
			return *Iter;
		}
	}

	return nullptr;
}

void ADkGameModeBase::OnGameOver(AActor* FocusedTarget, int WinningTeamId)
{
	UWorld* World{ GetWorld() };
	if (World)
	{
		for (TActorIterator<ADkPlayerControllerBase> Iter(World); Iter; ++Iter)
		{
			Iter->OnMatchFinished(FocusedTarget, WinningTeamId);
		}
	}
}
