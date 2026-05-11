#include "Widgets/DkPlayerTeamLayoutWidget.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Network/DkNetworkStatics.h"
#include "Widgets/DkPlayerTeamSlotWidget.h"

void UDkPlayerTeamLayoutWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TeamOneLayoutBox->ClearChildren();
	TeamTwoLayoutBox->ClearChildren();

	if (!PlayerTeamSlotWidgetClass)
	{
		return;
	}

	for (int i{}; i < UDkNetworkStatics::GetPlayerCountPerTeam() * 2; ++i)
	{
		UDkPlayerTeamSlotWidget* NewTeamSlotWidget{ CreateWidget<UDkPlayerTeamSlotWidget>(GetOwningPlayer(), PlayerTeamSlotWidgetClass) };
		TeamSlotWidgets.Add(NewTeamSlotWidget);

		UHorizontalBoxSlot* NewSlot;
		if (i < UDkNetworkStatics::GetPlayerCountPerTeam())
		{
			NewSlot = TeamOneLayoutBox->AddChildToHorizontalBox(NewTeamSlotWidget);
		}
		else
		{
			NewSlot = TeamTwoLayoutBox->AddChildToHorizontalBox(NewTeamSlotWidget);
		}

		NewSlot->SetPadding(FMargin{ PlayerSlotWidgetPadding });
	}
}

void UDkPlayerTeamLayoutWidget::UpdatePlayerSelection(const TArray<FDkPlayerSelectionInformation>& PlayerSelectionArray)
{
	for (UDkPlayerTeamSlotWidget* TeamSlotWidget : TeamSlotWidgets)
	{
		TeamSlotWidget->UpdateSlot(FString{}, nullptr);
	}

	for (const FDkPlayerSelectionInformation& PlayerSelection : PlayerSelectionArray)
	{
		if (!PlayerSelection.IsValid())
		{
			continue;
		}

		TeamSlotWidgets[PlayerSelection.GetPlayerSlot()]->UpdateSlot(
			PlayerSelection.GetPlayerName(), PlayerSelection.GetCharacterDefinition()
		);
	}
}
