#pragma once

#include "CoreMinimal.h"
#include "Player/DkPlayerInformationTypes.h"
#include "GameFramework/PlayerState.h"
#include "GenericTeamAgentInterface.h"

#include "DkPlayerState.generated.h"

class ADkGameStateBase;
class UDkPrimaryDA_CharacterDefinition;

/**
 * @brief Player state extension that mirrors lobby selection info and resolves selected pawn/team data.
 */
UCLASS()
class ADkPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	ADkPlayerState();

	/** @brief Called when the game starts or when spawned. */
	virtual void BeginPlay() override;
	
	/** @brief Replicates the player selection information. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** 
	 * @brief Copies properties to a new player state during seamless travel.
	 * 
	 * @note Need to enable seamless travel. Done in `ADkLobbyGameMode::ADkLobbyGameMode()`
	 */
	virtual void CopyProperties(APlayerState* NewPlayerState) override;

	/** @brief Returns the pawn class corresponding to the character the player selected in the lobby. */
	TSubclassOf<APawn> GetSelectedPawnClass() const;

	/** @brief Derives the team ID from the player's assigned lobby slot. */
	FGenericTeamId GetTeamIdBasedOnSlot() const;

	/** @brief Sets the character definition selected by the player, called on the server. */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSetSelectedCharacterDefinition(const UDkPrimaryDA_CharacterDefinition* NewCharacterDefinition);

private:

	/** @brief The player selection information for this player, replicated to all clients. */
	UPROPERTY(Replicated)
	FDkPlayerSelectionInformation PlayerSelectionInformation;

	/** @brief Cached reference to the game state for easy access to player selection information. */
	UPROPERTY()
	ADkGameStateBase* DkGameState;

	/** @brief Callback for when the player selection information is updated in the game state. */
	void OnPlayerSelectionChanged(const TArray<FDkPlayerSelectionInformation>& UpdatedPlayerSelectionArray);

};
