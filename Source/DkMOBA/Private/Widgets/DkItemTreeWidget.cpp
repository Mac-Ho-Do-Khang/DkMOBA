#include "Widgets/DkItemTreeWidget.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Widgets/DkSplineWidget.h"

void UDkItemTreeWidget::ClearTree()
{
	RootCanvasPanel->ClearChildren();
}

UUserWidget* UDkItemTreeWidget::CreateWidgetForNode(
	const IDkTreeNodeInterface* NodeInterface, 
	UCanvasPanelSlot*&          OutCanvasSlot) const
{
	if (!NodeInterface)
	{
		return nullptr;
	}

	UUserWidget* NodeWidget{ NodeInterface->GetWidget() };
	if (!NodeWidget)
	{
		return nullptr;
	}

	OutCanvasSlot = RootCanvasPanel->AddChildToCanvas(NodeWidget);
	if (OutCanvasSlot)
	{
		OutCanvasSlot->SetSize(NodeSize);
		OutCanvasSlot->SetAnchors(FAnchors{ 0.5f });
		OutCanvasSlot->SetAlignment(FVector2D{ 0.5f });
		OutCanvasSlot->SetZOrder(1);
	}

	return NodeWidget;
}

void UDkItemTreeWidget::CreateConnectionLine(UUserWidget* SourceWidget, UUserWidget* DestinationWidget) const
{
	if (!SourceWidget || !DestinationWidget)
	{
		return;
	}

	UDkSplineWidget* ConnectionLine{ CreateWidget<UDkSplineWidget>(GetOwningPlayer()) };
	UCanvasPanelSlot* ConnectionLineSlot{ RootCanvasPanel->AddChildToCanvas(ConnectionLine) };

	if (ConnectionLine && ConnectionLineSlot)
	{
		ConnectionLineSlot->SetAnchors(FAnchors{ 0.f });
		ConnectionLineSlot->SetAlignment(FVector2D{ 0.f });
		ConnectionLineSlot->SetPosition(FVector2D{ 0.f });
		ConnectionLineSlot->SetZOrder(0);
	}

	ConnectionLine->SetUpSpline(
		SourceWidget,
		DestinationWidget,
		SourceNodeConnectionOffset,
		DestinationNodeConnectionOffset,
		SourceNodeDirection,
		DestinationNodeDirection
	);
	ConnectionLine->SetSplineStyle(ConnectionLineColor, ConnectionLineThickness);
}
