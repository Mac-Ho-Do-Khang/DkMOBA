#include "Player/DkLobbyPlayerController.h"
#include "Framework/DkGameInstance.h"
#include "Framework/DkGameStateBase.h"
#include "GameFramework/PlayerState.h"
#include "Net/UnrealNetwork.h"

ADkLobbyPlayerController::ADkLobbyPlayerController()
{
	bAutoManageActiveCameraTarget = false;
}

void ADkLobbyPlayerController::ServerRequestStartMatch_Implementation()
{
	UDkGameInstance* DkGameInstance{ GetGameInstance<UDkGameInstance>() };
	if (DkGameInstance)
	{
		DkGameInstance->StartMatch();
	}
}

bool ADkLobbyPlayerController::ServerRequestStartMatch_Validate()
{
	return true;
}

void ADkLobbyPlayerController::ServerRequestSlotSelectionChange_Implementation(uint32 NewSlotId)
{
	if (!GetWorld())
	{
		return;
	}

	ADkGameStateBase* DkGameStateBase{ GetWorld()->GetGameState<ADkGameStateBase>() };
	if (!DkGameStateBase)
	{
		return;
	}

	DkGameStateBase->RequestPlayerSelectionUpdate(GetPlayerState<APlayerState>(), NewSlotId);
}

bool ADkLobbyPlayerController::ServerRequestSlotSelectionChange_Validate(uint32 NewSlotId)
{
	return true;
}

void ADkLobbyPlayerController::ServerStartHeroSelection_Implementation()
{
	if (!HasAuthority() || !GetWorld())
	{
		return;
	}

	for (FConstPlayerControllerIterator Iter{GetWorld()->GetPlayerControllerIterator() }; Iter; ++Iter)
	{
		if (ADkLobbyPlayerController* LobbyPlayerController{ Cast<ADkLobbyPlayerController>(*Iter) })
		{
			LobbyPlayerController->ClientStartHeroSelection();
		}
	}
}

bool ADkLobbyPlayerController::ServerStartHeroSelection_Validate()
{
	return true;
}

void ADkLobbyPlayerController::ClientStartHeroSelection_Implementation()
{
	OnSwitchToHeroSelection.ExecuteIfBound();
}
