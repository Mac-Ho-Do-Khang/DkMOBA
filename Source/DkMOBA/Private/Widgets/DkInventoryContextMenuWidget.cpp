#include "Widgets/DkInventoryContextMenuWidget.h"

FOnButtonClickedEvent& UDkInventoryContextMenuWidget::GetSellButtonClickedEvent() const
{
	return SellButton->OnClicked;
}

FOnButtonClickedEvent& UDkInventoryContextMenuWidget::GetUseButtonClickedEvent() const
{
	return UseButton->OnClicked;
}
