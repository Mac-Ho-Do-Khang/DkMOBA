#include "Framework/DkGameStateBase.h"
#include "Net/UnrealNetwork.h"

void ADkGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(ADkGameStateBase, PlayerSelectionArray, COND_None, REPNOTIFY_Always);
}

void ADkGameStateBase::RequestPlayerSelectionUpdate(const APlayerState* RequestingPlayerState, uint8 DesiredSlotId)
{
	if (!HasAuthority() || IsSlotOccupied(DesiredSlotId))
	{
		return;
	}

	FDkPlayerSelectionInformation* PlayerSelectionInfo{
		PlayerSelectionArray.FindByPredicate([&](const FDkPlayerSelectionInformation& Info)
		{
			return Info.IsForPlayer(RequestingPlayerState);
		})
	};

	if (PlayerSelectionInfo)
	{
		PlayerSelectionInfo->SetPlayerSlot(DesiredSlotId);
	}
	else
	{
		PlayerSelectionArray.Emplace(DesiredSlotId, RequestingPlayerState);
	}

	OnPlayerSelectionUpdated.Broadcast(PlayerSelectionArray);
}

bool ADkGameStateBase::IsSlotOccupied(uint8 SlotId) const
{
	for (const FDkPlayerSelectionInformation& SelectionInfo : PlayerSelectionArray)
	{
		if (SelectionInfo.GetPlayerSlot() == SlotId)
		{
			return true;
		}
	}

	return false;
}

void ADkGameStateBase::OnRep_PlayerSelectionArray()
{
	OnPlayerSelectionUpdated.Broadcast(PlayerSelectionArray);
}