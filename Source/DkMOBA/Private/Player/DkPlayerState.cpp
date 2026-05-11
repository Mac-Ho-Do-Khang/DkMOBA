#include "Player/DkPlayerState.h"
#include "Character/DkCharacterBase.h"
#include "Character/DkPrimaryDA_CharacterDefinition.h"
#include "Framework/DkGameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Network/DkNetworkStatics.h"
#include "Player/DkPlayerInformationTypes.h"

ADkPlayerState::ADkPlayerState()
{
	bReplicates = true;

	// The player state shall update as frequently as possible to ensure that the player selection information is replicated to clients in a timely manner.
	NetUpdateFrequency = 100.f;
}

void ADkPlayerState::BeginPlay()
{
	Super::BeginPlay();

	DkGameState = Cast<ADkGameStateBase>(UGameplayStatics::GetGameState(this));
	if (DkGameState)
	{
		DkGameState->OnPlayerSelectionUpdated.AddUObject(this, &ADkPlayerState::OnPlayerSelectionChanged);
	}
}

void ADkPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ADkPlayerState, PlayerSelectionInformation);
}

void ADkPlayerState::CopyProperties(APlayerState* NewPlayerState)
{
	Super::CopyProperties(NewPlayerState);

	if (ADkPlayerState* NewDkPlayerState{ Cast<ADkPlayerState>(NewPlayerState) })
	{
		NewDkPlayerState->PlayerSelectionInformation = this->PlayerSelectionInformation;
	}
}

TSubclassOf<APawn> ADkPlayerState::GetSelectedPawnClass() const
{
	if (PlayerSelectionInformation.GetCharacterDefinition())
	{
		return PlayerSelectionInformation.GetCharacterDefinition()->LoadCharacterClass();
	}

	return nullptr;
}

FGenericTeamId ADkPlayerState::GetTeamIdBasedOnSlot() const
{
	return PlayerSelectionInformation.GetPlayerSlot() < UDkNetworkStatics::GetPlayerCountPerTeam() 
		? FGenericTeamId{ 0 } : FGenericTeamId{ 1 };
}

void ADkPlayerState::ServerSetSelectedCharacterDefinition_Implementation(const UDkPrimaryDA_CharacterDefinition* NewCharacterDefinition)
{
	if (!DkGameState || !NewCharacterDefinition)
	{
		return;
	}

	if (DkGameState->IsCharacterDefinitionSelected(NewCharacterDefinition))
	{
		return;
	}

	if (PlayerSelectionInformation.GetCharacterDefinition())
	{
		DkGameState->DeselectCharacter(PlayerSelectionInformation.GetCharacterDefinition());
	}

	PlayerSelectionInformation.SetCharacterDefinition(NewCharacterDefinition);
	DkGameState->SetCharacterSelected(this, NewCharacterDefinition);
}

bool ADkPlayerState::ServerSetSelectedCharacterDefinition_Validate(const UDkPrimaryDA_CharacterDefinition* NewCharacterDefinition)
{
	return true;
}

void ADkPlayerState::OnPlayerSelectionChanged(const TArray<FDkPlayerSelectionInformation>& UpdatedPlayerSelectionArray)
{
	for (const FDkPlayerSelectionInformation& PlayerSelectionInfo : UpdatedPlayerSelectionArray)
	{
		if (PlayerSelectionInfo.IsForPlayer(this))
		{
			PlayerSelectionInformation = PlayerSelectionInfo;
		}
	}
}
