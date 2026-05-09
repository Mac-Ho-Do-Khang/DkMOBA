#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Player/DkPlayerInformationTypes.h"

#include "DkGameStateBase.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnPlayerSelectionUpdated, const TArray<FDkPlayerSelectionInformation>& /*UpdatedPlayerSelectionArray*/);

/**
 * 
 */
UCLASS()
class ADkGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:

	/** @brief Delegate called when the player selection information is updated. */
	FDkOnPlayerSelectionUpdated OnPlayerSelectionUpdated;

	/** @brief Replicates the player selection array. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** @brief Handles a request from a player to update their selection. */
	void RequestPlayerSelectionUpdate(const APlayerState* RequestingPlayerState, uint8 DesiredSlotId);

	/** @brief Checks if a given player slot is occupied. */
	bool IsSlotOccupied(uint8 SlotId) const;

	/** @brief Returns the current player selection array. */
	const TArray<FDkPlayerSelectionInformation>& GetPlayerSelectionArray() const { return PlayerSelectionArray; }

private:

	/** @brief Array of player selection information for all players in the game. */
	UPROPERTY(ReplicatedUsing = OnRep_PlayerSelectionArray)
	TArray<FDkPlayerSelectionInformation> PlayerSelectionArray;
	
	/** @brief Updates the player selection array and notifies clients of the change. */
	UFUNCTION()
	void OnRep_PlayerSelectionArray();

};
