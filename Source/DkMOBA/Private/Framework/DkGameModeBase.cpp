#include "Framework/DkGameModeBase.h"
#include "EngineUtils.h"
#include "Framework/DkStormCore.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerStart.h"
#include "Network/DkGameSession.h"
#include "Player/DkPlayerControllerBase.h"
#include "Player/DkPlayerState.h"

ADkGameModeBase::ADkGameModeBase()
{
	GameSessionClass = ADkGameSession::StaticClass();
}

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

UClass* ADkGameModeBase::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	ADkPlayerState* DkPlayerState{ InController->GetPlayerState<ADkPlayerState>() };
	if (DkPlayerState && DkPlayerState->GetSelectedPawnClass())
	{
		return DkPlayerState->GetSelectedPawnClass();
	}

	return BackUpPawnClass;
}

APawn* ADkGameModeBase::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, AActor* StartSpot)
{
	IGenericTeamAgentInterface* NewPlayerTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(NewPlayer) };
	FGenericTeamId TeamIDForNewPlayer{ GetTeamIDForPlayer(NewPlayer) };

	if (NewPlayerTeamAgentInterface)
	{
		NewPlayerTeamAgentInterface->SetGenericTeamId(TeamIDForNewPlayer);
	}

	StartSpot = FindNextStartSpotForTeam(TeamIDForNewPlayer);
	NewPlayer->StartSpot = StartSpot;

	return Super::SpawnDefaultPawnFor_Implementation(NewPlayer, StartSpot);
}

FGenericTeamId ADkGameModeBase::GetTeamIDForPlayer(const AController* InController) const
{
	ADkPlayerState* DkPlayerState{ InController->GetPlayerState<ADkPlayerState>() };
	if (DkPlayerState && DkPlayerState->GetSelectedPawnClass())
	{
		return DkPlayerState->GetTeamIdBasedOnSlot();
	}

	static int PlayerCount = 0;
	++PlayerCount;

	return FGenericTeamId(PlayerCount % 2); // Simple logic to assign players to two teams based on player count
}

AActor* ADkGameModeBase::FindNextStartSpotForTeam(const FGenericTeamId& TeamID) const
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
