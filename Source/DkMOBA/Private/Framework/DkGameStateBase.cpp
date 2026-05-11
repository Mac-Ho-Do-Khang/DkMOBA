#include "Framework/DkGameStateBase.h"
#include "Player/DkPlayerInformationTypes.h"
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

void ADkGameStateBase::SetCharacterSelected(
	const APlayerState*                     SelectedPlayerState, 
	const UDkPrimaryDA_CharacterDefinition* SelectedCharacter)
{
	if (IsCharacterDefinitionSelected(SelectedCharacter))
	{
		return;
	}

	FDkPlayerSelectionInformation* PlayerSelectionInfo{
		PlayerSelectionArray.FindByPredicate([&](const FDkPlayerSelectionInformation& Info)
		{
			return Info.IsForPlayer(SelectedPlayerState);
		})
	};

	if (PlayerSelectionInfo)
	{
		PlayerSelectionInfo->SetCharacterDefinition(SelectedCharacter);
		OnPlayerSelectionUpdated.Broadcast(PlayerSelectionArray);
	}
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

bool ADkGameStateBase::IsCharacterDefinitionSelected(const UDkPrimaryDA_CharacterDefinition* CharacterDefinition) const
{
	const FDkPlayerSelectionInformation* PlayerSelectionInfo{
		PlayerSelectionArray.FindByPredicate([&](const FDkPlayerSelectionInformation& Info)
		{
			return Info.GetCharacterDefinition() == CharacterDefinition;
		})
	};

	return PlayerSelectionInfo != nullptr;
}

void ADkGameStateBase::DeselectCharacter(const UDkPrimaryDA_CharacterDefinition* DeselectedCharacterDefinition)
{
	if (!DeselectedCharacterDefinition)
	{
		return;
	}

	FDkPlayerSelectionInformation* PlayerSelectionInfo{
	PlayerSelectionArray.FindByPredicate([&](const FDkPlayerSelectionInformation& Info)
	{
		return Info.GetCharacterDefinition() == DeselectedCharacterDefinition;
	})
	};

	if (PlayerSelectionInfo)
	{
		PlayerSelectionInfo->SetCharacterDefinition(nullptr);
		OnPlayerSelectionUpdated.Broadcast(PlayerSelectionArray);
	}
}

bool ADkGameStateBase::CanStartHeroSelection() const
{
	return PlayerSelectionArray.Num() == PlayerArray.Num();
}

bool ADkGameStateBase::CanStartMatch() const
{
	for (const FDkPlayerSelectionInformation& PlayerSelection : PlayerSelectionArray)
	{
		if (PlayerSelection.GetCharacterDefinition() == nullptr)
		{
			return false;
		}
	}

	return true;
}

void ADkGameStateBase::OnRep_PlayerSelectionArray()
{
	OnPlayerSelectionUpdated.Broadcast(PlayerSelectionArray);
}