#include "Widgets/DkWaitingWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UDkWaitingWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

FOnButtonClickedEvent& UDkWaitingWidget::ClearAndGetButtonClickedEvent()
{
	CancelButton->OnClicked.Clear();
	return CancelButton->OnClicked;
}

void UDkWaitingWidget::SetWaitInfoText(const FText& InText, bool bAllowCancel)
{
	if (CancelButton)
	{
		CancelButton->SetVisibility(bAllowCancel ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	if (WaitingInfoText)
	{
		WaitingInfoText->SetText(InText);
	}
}