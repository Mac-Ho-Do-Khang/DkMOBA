#include "Widgets/DkTeamSelectionWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UDkTeamSelectionWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SelectButton->OnClicked.AddDynamic(this, &UDkTeamSelectionWidget::OnSelectButtonClicked);
}

void UDkTeamSelectionWidget::UpdateSlotInformation(const FString& PlayerNickName)
{
	InformationText->SetText(FText::FromString(PlayerNickName));
}

void UDkTeamSelectionWidget::OnSelectButtonClicked()
{
	OnSlotClicked.Broadcast(SlotId);
}
