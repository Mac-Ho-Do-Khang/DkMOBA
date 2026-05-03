#include "Widgets/DkInventoryItemDragDropOperation.h"
#include "Widgets/DkInventoryItemWidget.h"
#include "Widgets/DkItemWidget.h"

void UDkInventoryItemDragDropOperation::SetDraggedItem(UDkInventoryItemWidget* DraggedItem)
{
	Payload = DraggedItem;
	if (DraggedItemVisualClass)
	{
		UDkItemWidget* DraggedItemWidget{ CreateWidget<UDkItemWidget>(GetWorld(), DraggedItemVisualClass) };
		if (DraggedItemWidget)
		{
			DraggedItemWidget->SetItemIcon(DraggedItem->GetIconTexture());
			DefaultDragVisual = DraggedItemWidget;
		}
	}
}
