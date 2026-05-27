#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Player/DkPlayerInformationTypes.h"

#include "DkGameStateBase.generated.h"

class UDkPrimaryDA_CharacterDefinition;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnPlayerSelectionUpdatedDelegate, const TArray<FDkPlayerSelectionInformation>& /*UpdatedPlayerSelectionArray*/);

/**
 * @brief Replicated game state that tracks lobby slot assignments and character selections for all players.
 */
UCLASS()
class ADkGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:

	/** @brief Delegate called when the player selection information is updated. */
	FDkOnPlayerSelectionUpdatedDelegate OnPlayerSelectionUpdated;

	/** @brief Replicates the player selection array. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** @brief Handles a request from a player to update their selection. */
	void RequestPlayerSelectionUpdate(const APlayerState* RequestingPlayerState, uint8 DesiredSlotId);

	/** @brief Sets the character selected by a player. */
	void SetCharacterSelected(const APlayerState* SelectedPlayerState, const UDkPrimaryDA_CharacterDefinition* SelectedCharacter);

	/** @brief Checks if a given player slot is occupied. */
	bool IsSlotOccupied(uint8 SlotId) const;

	/** @brief Checks if a given character definition is already selected by any player. */
	bool IsCharacterDefinitionSelected(const UDkPrimaryDA_CharacterDefinition* CharacterDefinition) const;

	/** @brief Deselects the character for a given player. */
	void DeselectCharacter(const UDkPrimaryDA_CharacterDefinition* DeselectedCharacterDefinition);

	/** @brief Returns the current player selection array. */
	const TArray<FDkPlayerSelectionInformation>& GetPlayerSelectionArray() const { return PlayerSelectionArray; }

	/** @brief Checks if the hero selection phase can be started, only when all players have made their team selections. */
	bool CanStartHeroSelection() const;

	/** @brief Checks if the match can be started, only when all players have made their team and character selections. */
	bool CanStartMatch() const;

private:

	/** @brief Array of player selection information for all players in the game. */
	UPROPERTY(ReplicatedUsing = OnRep_PlayerSelectionArray)
	TArray<FDkPlayerSelectionInformation> PlayerSelectionArray;
	
	/** @brief Updates the player selection array and notifies clients of the change. */
	UFUNCTION()
	void OnRep_PlayerSelectionArray();

};
