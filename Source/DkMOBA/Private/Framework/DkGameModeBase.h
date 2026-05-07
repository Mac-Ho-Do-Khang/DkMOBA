#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GenericTeamAgentInterface.h"

#include "DkGameModeBase.generated.h"
 
class ADkStormCore;

/**
 * @brief Base game mode that handles team-based player spawning and monitors win conditions.
 *
 * Overrides player controller spawning to assign team IDs and finds the appropriate
 * start spot per team. Listens to the `ADkStormCore` actor for the game-over event.
 */
UCLASS()
class ADkGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** @brief Override to spawn our custom player controller */
	virtual APlayerController* SpawnPlayerController(ENetRole InRemoteRole, const FString& Options) override;

	/** @brief Override to perform any necessary setup when the game starts */
	virtual void StartPlay() override;

private:

	/** @brief Gets the team ID for a given player controller */
	FGenericTeamId GetTeamIDForPlayer(const APlayerController* PlayerController) const;

	/** @brief Finds the next available start spot for a given team ID */
	AActor* FindNextStartSpotForTeam(const FGenericTeamId& TeamID) const;

	/** @brief Map of team IDs to their corresponding start spot names for player spawning */
	UPROPERTY(EditDefaultsOnly, Category = "Team")
	TMap<FGenericTeamId, FName> TeamIDToStartSpotMap;

	/** @brief Finds and returns a reference to the StormCore actor in the world */
	ADkStormCore* GetStormCore() const;

	/** @brief Handler for when the game is over, called when the StormCore's goal is reached */
	void OnGameOver(AActor* FocusedTarget, int WinningTeamId);
	
};
