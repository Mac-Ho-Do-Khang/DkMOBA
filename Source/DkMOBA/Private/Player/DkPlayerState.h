#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Player/DkPlayerInformationTypes.h"

#include "DkPlayerState.generated.h"

class ADkGameStateBase;
class UDkPrimaryDA_CharacterDefinition;

/**
 * 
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
