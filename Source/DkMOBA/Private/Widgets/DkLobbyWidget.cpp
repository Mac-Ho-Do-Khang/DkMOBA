#include "Widgets/DkLobbyWidget.h"
#include "Audio/DkMusicSubsystem.h"
#include "Character/DkPrimaryDA_CharacterDefinition.h"
#include "Components/Button.h"
#include "Components/TileView.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/WidgetSwitcher.h"
#include "Framework/DkAssetManager.h"
#include "Framework/DkGameStateBase.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Network/DkNetworkStatics.h"
#include "Player/DkPlayerState.h"
#include "Player/DkLobbyPlayerController.h"
#include "Widgets/DkAbilityListView.h"
#include "Widgets/DkCharacterDisplay.h"
#include "Widgets/DkCharacterEntryWidget.h"
#include "Widgets/DkPlayerTeamLayoutWidget.h"
#include "Widgets/DkTeamSelectionWidget.h"

void UDkLobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ClearAndPopulateTeamSelectionSlots();
	ConfigureGameState();

	LobbyPlayerController = GetOwningPlayer<ADkLobbyPlayerController>();
	if (LobbyPlayerController)
	{
		LobbyPlayerController->OnSwitchToHeroSelection.BindUObject(this, &UDkLobbyWidget::SwitchToHeroSelection);
	}

	StartHeroSelectionButton->SetIsEnabled(false);
	StartHeroSelectionButton->OnClicked.AddDynamic(this, &UDkLobbyWidget::OnStartHeroSelectionButtonClicked);
	StartMatchButton->SetIsEnabled(false);
	StartMatchButton->OnClicked.AddDynamic(this, &UDkLobbyWidget::OnStartMatchButtonClicked);

	UDkAssetManager::Get().LoadCharacterDefinitions(
		FStreamableDelegate::CreateUObject(this, &UDkLobbyWidget::OnCharactersDefinitionLoaded)
	);

	if (CharacterSelectionTileView)
	{
		CharacterSelectionTileView->OnItemSelectionChanged().AddUObject(this, &UDkLobbyWidget::OnCharacterSelected);
	}

	SpawnCharacterDisplay();

	if (UDkMusicSubsystem* MusicSubsystem{ UDkMusicSubsystem::Get(this) })
	{
		MusicSubsystem->ApplyMenuAudio(LobbyMenuAudioTag);
	}
}

void UDkLobbyWidget::ClearAndPopulateTeamSelectionSlots()
{
	// Clear existing slots
	TeamSelectionSlotGridPanel->ClearChildren();

	// Populate the team selection slots
	for (uint8 i{}; i < UDkNetworkStatics::GetPlayerCountPerTeam() * 2; ++i)
	{
		UDkTeamSelectionWidget* NewSelectionSlot{ CreateWidget<UDkTeamSelectionWidget>(this, TeamSelectionWidgetClass) };
		if (NewSelectionSlot)
		{
			NewSelectionSlot->SetSlotId(i);

			UUniformGridSlot* NewGridSlot{ TeamSelectionSlotGridPanel->AddChildToUniformGrid(NewSelectionSlot) };
			if (NewGridSlot)
			{
				NewGridSlot->SetRow(i % UDkNetworkStatics::GetPlayerCountPerTeam());
				NewGridSlot->SetColumn(i < UDkNetworkStatics::GetPlayerCountPerTeam() ? 0 : 1);
			}

			NewSelectionSlot->OnSlotClicked.AddUObject(this, &UDkLobbyWidget::OnSlotSelected);
			TeamSelectionSlots.Add(NewSelectionSlot);
		}
	}
}

void UDkLobbyWidget::OnSlotSelected(uint8 NewSlotId)
{
	if (LobbyPlayerController)
	{
		LobbyPlayerController->ServerRequestSlotSelectionChange(NewSlotId);
	}
}

void UDkLobbyWidget::OnCharacterSelected(UObject* SelectedObject)
{
	if (!DkPlayerState)
	{
		DkPlayerState = GetOwningPlayerState<ADkPlayerState>();
	}

	if (!DkPlayerState)
	{
		return;
	}

	if (const UDkPrimaryDA_CharacterDefinition* SelectedCharacterDefinition{ Cast<UDkPrimaryDA_CharacterDefinition>(SelectedObject) })
	{
		DkPlayerState->ServerSetSelectedCharacterDefinition(SelectedCharacterDefinition);
	}
}

void UDkLobbyWidget::UpdatePlayerSelectionDisplay(const TArray<FDkPlayerSelectionInformation>& PlayerSelections)
{
	for (UDkTeamSelectionWidget* SelectionSlot : TeamSelectionSlots)
	{
		SelectionSlot->UpdateSlotInformation("Empty");
	}

	for (UUserWidget* CharacterEntry : CharacterSelectionTileView->GetDisplayedEntryWidgets())
	{
		if (UDkCharacterEntryWidget * CharacterEntryWidget{ Cast<UDkCharacterEntryWidget>(CharacterEntry) })
		{
			CharacterEntryWidget->SetSelected(false);
		}
	}

	for (const FDkPlayerSelectionInformation& PlayerSelection : PlayerSelections)
	{
		if (!PlayerSelection.IsValid())
		{
			continue;
		}

		if (TeamSelectionSlots.IsValidIndex(PlayerSelection.GetPlayerSlot()))
		{
			TeamSelectionSlots[PlayerSelection.GetPlayerSlot()]->UpdateSlotInformation(PlayerSelection.GetPlayerName());
		}

		if (UDkCharacterEntryWidget * SelectedEntry{
			CharacterSelectionTileView->GetEntryWidgetFromItem<UDkCharacterEntryWidget>(PlayerSelection.GetCharacterDefinition())
			})
		{
			SelectedEntry->SetSelected(true);
		}

		if (PlayerSelection.IsForPlayer(GetOwningPlayerState()))
		{
			UpdateCharacterDisplay(PlayerSelection);
		}
	}

	if (DkGameState)
	{
		StartHeroSelectionButton->SetIsEnabled(DkGameState->CanStartHeroSelection());
		StartMatchButton->SetIsEnabled(DkGameState->CanStartMatch());
	}

	if (PlayerTeamLayoutWidget)
	{
		PlayerTeamLayoutWidget->UpdatePlayerSelection(PlayerSelections);
	}
}

void UDkLobbyWidget::OnStartHeroSelectionButtonClicked()
{
	if (LobbyPlayerController)
	{
		LobbyPlayerController->ServerStartHeroSelection();
	}
}

void UDkLobbyWidget::OnStartMatchButtonClicked()
{
	if (LobbyPlayerController)
	{
		LobbyPlayerController->ServerRequestStartMatch();
	}
}

void UDkLobbyWidget::OnCharactersDefinitionLoaded()
{
	TArray<UDkPrimaryDA_CharacterDefinition*> LoadedCharacterDefinitions;
	if (UDkAssetManager::Get().GetLoadedCharacterDefinitions(LoadedCharacterDefinitions))
	{
		CharacterSelectionTileView->SetListItems(LoadedCharacterDefinitions);
	}
}

void UDkLobbyWidget::SwitchToHeroSelection()
{
	MainSwitcher->SetActiveWidget(HeroSelectionRoot);
}

void UDkLobbyWidget::ConfigureGameState()
{
	UWorld* World{ GetWorld() };
	if (!World)
	{
		return;
	}

	DkGameState = World->GetGameState<ADkGameStateBase>();
	if (!DkGameState)
	{
		World->GetTimerManager().SetTimer(
			GameStateConfigurationTimerHandle, this, &UDkLobbyWidget::ConfigureGameState, 1.f, false
		); // Retry after 1 second if the game state isn't valid yet (e.g., due to replication delay)
	}
	else
	{
		DkGameState->OnPlayerSelectionUpdated.AddUObject(this, &UDkLobbyWidget::UpdatePlayerSelectionDisplay);
		UpdatePlayerSelectionDisplay(DkGameState->GetPlayerSelectionArray());
	}
}

void UDkLobbyWidget::SpawnCharacterDisplay()
{
	if (!CharacterDisplayClass || CharacterDisplay)
	{
		return;
	}

	FTransform CharacterDisplayTransform{ FTransform::Identity };
	AActor* PlayerStart{ UGameplayStatics::GetActorOfClass(GetWorld(), APlayerStart::StaticClass()) };
	if (PlayerStart)
	{
		CharacterDisplayTransform = PlayerStart->GetActorTransform();
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	CharacterDisplay = GetWorld()->SpawnActor<ADkCharacterDisplay>(CharacterDisplayClass, CharacterDisplayTransform, SpawnParameters);
	GetOwningPlayer()->SetViewTarget(CharacterDisplay);
}

void UDkLobbyWidget::UpdateCharacterDisplay(const FDkPlayerSelectionInformation& PlayerSelection)
{
	if (!PlayerSelection.GetCharacterDefinition())
	{
		return;
	}

	CharacterDisplay->ConfigureWithCharacterDefinition(PlayerSelection.GetCharacterDefinition());
	AbilityListView->ClearListItems();

	const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>* CharacterAbilities{ 
		PlayerSelection.GetCharacterDefinition()->GetDisplayedAbilities()
	};
	if (CharacterAbilities)
	{
		AbilityListView->ConfigureAbilitiesDisplay(*CharacterAbilities);
	}
}
