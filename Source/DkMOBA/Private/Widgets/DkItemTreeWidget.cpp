#include "Widgets/DkItemTreeWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Widgets/DkSplineWidget.h"

void UDkItemTreeWidget::DrawTreeFromNode(const IDkTreeNodeInterface* StartNodeInterface)
{
	if (!StartNodeInterface)
	{
		return;
	}
	
	if (CurrentCenterItem == StartNodeInterface->GetItemObject())
	{
		return;
	}

	ClearTree();
	CurrentCenterItem = StartNodeInterface->GetItemObject();

	float NextLeafXPosition{ 0.f };
	UCanvasPanelSlot* CenterNodeWidgetSlot{ nullptr };
	UUserWidget* CenterNodeWidget{
		bHighlightCenterNode
			? CreateHighlightedCenterNodeWidget(StartNodeInterface, CenterNodeWidgetSlot)
			: CreateWidgetForNode(StartNodeInterface, CenterNodeWidgetSlot)
	};
	TArray<UCanvasPanelSlot*> LowerStreamSlots, UpperStreamSlots;

	DrawStream(false, StartNodeInterface, CenterNodeWidget, CenterNodeWidgetSlot, 0, NextLeafXPosition, LowerStreamSlots);
	double LowerStreamMaxXPosition{ NextLeafXPosition - NodeSize.X - NodeGap.X }; // Subtract the gap added after the last leaf node
	double LowerMoveAmount{ 0.f - LowerStreamMaxXPosition / 2.f };
	for (UCanvasPanelSlot* LowerStreamSlot : LowerStreamSlots)
	{
		LowerStreamSlot->SetPosition(LowerStreamSlot->GetPosition() + FVector2D{ LowerMoveAmount, 0.f });
	}

	NextLeafXPosition = 0.f; // Reset the next leaf X position for the upper stream to start from the leftmost position

	DrawStream(true, StartNodeInterface, CenterNodeWidget, CenterNodeWidgetSlot, 0, NextLeafXPosition, UpperStreamSlots);
	double UpperStreamMaxXPosition{ NextLeafXPosition - NodeSize.X - NodeGap.X }; // Subtract the gap added after the last leaf node
	double UpperMoveAmount{ 0.f - UpperStreamMaxXPosition / 2.f };
	for (UCanvasPanelSlot* UpperStreamSlot : UpperStreamSlots)
	{
		UpperStreamSlot->SetPosition(UpperStreamSlot->GetPosition() + FVector2D{ UpperMoveAmount, 0.f });
	}

	CenterNodeWidgetSlot->SetPosition(FVector2D::Zero());
}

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

UUserWidget* UDkItemTreeWidget::CreateHighlightedCenterNodeWidget(
	const IDkTreeNodeInterface* NodeInterface,
	UCanvasPanelSlot*&          OutCanvasSlot) const
{
	// Create the node widget exactly like any other node, so it stays a direct child of the canvas
	// and the connection splines keep anchoring to its (parent-relative) geometry. Wrapping the node
	// inside the border would re-parent it and break that geometry, so the highlight is a sibling.
	UUserWidget* NodeWidget{ CreateWidgetForNode(NodeInterface, OutCanvasSlot) };
	if (!NodeWidget)
	{
		return nullptr;
	}

	// Add the highlight border as a separate sibling, centered on the center node (which is always
	// positioned at the canvas center) and sitting just behind it, so it frames the node without
	// affecting the node's geometry.
	UBorder* HighlightBorder{ WidgetTree->ConstructWidget<UBorder>() };
	HighlightBorder->SetBrush(CenterNodeHighlightStyle.MakeBrush());

	if (UCanvasPanelSlot* HighlightSlot{ RootCanvasPanel->AddChildToCanvas(HighlightBorder) })
	{
		const FMargin& HighlightPadding{ CenterNodeHighlightStyle.Padding };
		const FVector2D HighlightExtent{
			HighlightPadding.Left + HighlightPadding.Right,
			HighlightPadding.Top + HighlightPadding.Bottom
		};

		HighlightSlot->SetSize(NodeSize + HighlightExtent);
		HighlightSlot->SetAnchors(FAnchors{ 0.5f });
		HighlightSlot->SetAlignment(FVector2D{ 0.5f });
		HighlightSlot->SetPosition(FVector2D::Zero()); // The center node is always at the canvas center
		HighlightSlot->SetZOrder(0);                   // Behind the node so the icon stays on top; the frame extends beyond it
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

void UDkItemTreeWidget::DrawStream(
	bool						bUpperStream, 
	const IDkTreeNodeInterface* StartNodeInterface, 
	UUserWidget*				StartNodeWidget, 
	UCanvasPanelSlot*			StartNodeSlot,
	int							StartNodeDepth, 
	float&						NextLeafXPosition, 
	TArray<UCanvasPanelSlot*>&	OutStreamSlots)
{
	TArray<const IDkTreeNodeInterface*> NextNodeInterfaces{ 
		bUpperStream ? StartNodeInterface->GetInputs() : StartNodeInterface->GetOutputs()
	};

	double StartNodeYPosition{ (NodeSize.Y + NodeGap.Y) * StartNodeDepth * (bUpperStream ? -1 : 1) };
	
	// If there are no child nodes (i.e., at leaf node), position the current node at the next available leaf position
	if (NextNodeInterfaces.Num() == 0)
	{
		StartNodeSlot->SetPosition(FVector2D{ NextLeafXPosition, StartNodeYPosition });
		NextLeafXPosition += NodeSize.X + NodeGap.X;
		return;
	}

	// Used to calculate the average X position of the child nodes for positioning the current node
	float NextNodeXPositionSum{ 0.f };

	// If there are child nodes, position them accordingly
	for (const IDkTreeNodeInterface* ChildNodeInterface : NextNodeInterfaces)
	{
		UCanvasPanelSlot* ChildNodeWidgetSlot;
		UUserWidget* ChildNodeWidget{ CreateWidgetForNode(ChildNodeInterface, ChildNodeWidgetSlot) };
		OutStreamSlots.Add(ChildNodeWidgetSlot);

		if (bUpperStream)
		{
			CreateConnectionLine(ChildNodeWidget, StartNodeWidget);
		}
		else
		{
			CreateConnectionLine(StartNodeWidget, ChildNodeWidget);
		}

		DrawStream(bUpperStream, ChildNodeInterface, ChildNodeWidget, ChildNodeWidgetSlot, StartNodeDepth + 1, NextLeafXPosition, OutStreamSlots);
		NextNodeXPositionSum += ChildNodeWidgetSlot->GetPosition().X;
	}

	// Position the current node at the average X position of its child nodes
	float StartNodeXPosition{ NextNodeXPositionSum / NextNodeInterfaces.Num() };
	StartNodeSlot->SetPosition(FVector2D{ StartNodeXPosition, StartNodeYPosition });
}
