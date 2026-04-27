#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GenericTeamAgentInterface.h"
#include "DkGameModeBase.generated.h"
 
/**
 * 
 */
UCLASS()
class ADkGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** @brief Override to spawn our custom player controller */
	virtual APlayerController* SpawnPlayerController(ENetRole InRemoteRole, const FString& Options) override;

private:

	/** @brief Gets the team ID for a given player controller */
	FGenericTeamId GetTeamIDForPlayer(const APlayerController* PlayerController) const;

	/** @brief Finds the next available start spot for a given team ID */
	TObjectPtr<AActor> FindNextStartSpotForTeam(const FGenericTeamId& TeamID) const;

	/** @brief Map of team IDs to their corresponding start spot names for player spawning */
	UPROPERTY(EditDefaultsOnly, Category = "Team")
	TMap<FGenericTeamId, FName> TeamIDToStartSpotMap;
	
};
