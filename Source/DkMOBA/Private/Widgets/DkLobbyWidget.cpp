#include "Widgets/DkLobbyWidget.h"
#include "Components/Button.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Components/WidgetSwitcher.h"
#include "Network/DkNetworkStatics.h"
#include "Widgets/DkTeamSelectionWidget.h"

void UDkLobbyWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ClearAndPopulateTeamSelectionSlots();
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
	UE_LOG(LogTemp, Warning, TEXT("Slot %d selected"), NewSlotId);
}
