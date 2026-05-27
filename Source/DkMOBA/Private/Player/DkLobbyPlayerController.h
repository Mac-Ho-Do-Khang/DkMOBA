#pragma once

#include "CoreMinimal.h"
#include "Player/DkMenuPlayerController.h"
#include "DkLobbyPlayerController.generated.h"

DECLARE_DELEGATE(FDkOnSwitchToHeroSelectionDelegate);

/**
 * @brief Lobby player controller that handles team slot changes, hero selection transition, and match-start requests.
 */
UCLASS()
class ADkLobbyPlayerController : public ADkMenuPlayerController
{
	GENERATED_BODY()
	
public:

	ADkLobbyPlayerController();

	/** @brief Requests a change in the player's selected slot in the lobby. */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRequestSlotSelectionChange(uint32 NewSlotId);

	/** @brief Loops through all player controllers and notifies them to transition to the hero selection screen. */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerStartHeroSelection();

	/** @brief Requests the server to start the match, transitioning all players to the game level. */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRequestStartMatch();

	/** @brief Notifies the client to transition to the hero selection screen. */
	UFUNCTION(Client, Reliable)
	void ClientStartHeroSelection();

	FDkOnSwitchToHeroSelectionDelegate OnSwitchToHeroSelection;

private:

};
