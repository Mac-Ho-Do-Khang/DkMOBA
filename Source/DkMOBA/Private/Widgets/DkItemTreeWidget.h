#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateBrush.h"
#include "Widgets/DkHighlightBorderStyle.h"
#include "Widgets/DkTreeNodeInterface.h"

#include "DkItemTreeWidget.generated.h"

class UBorder;
class UCanvasPanel;
class UCanvasPanelSlot;
class UUserWidget;

/**
 * @brief Widget that renders an item crafting tree as a graph of nodes connected by Bézier splines.
 *
 * Traverses the `IDkTreeNodeInterface` hierarchy and positions each node on a canvas,
 * drawing curved connections between ingredient and output nodes.
 */
UCLASS()
class UDkItemTreeWidget : public UUserWidget
{
	GENERATED_BODY()

// ----------------------------------------------------------------------------
//						Tree Building
// ----------------------------------------------------------------------------

public:

	/** @brief Draws the tree of nodes connected to the specified start node interface. */
	void DrawTreeFromNode(const IDkTreeNodeInterface* StartNodeInterface);

private:

	/** @brief The root canvas panel that contains all the nodes and connections in the tree. */
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* RootCanvasPanel;

	/** @brief The item object of the currently drawn tree, used to avoid redrawing the same tree multiple times. */
	const UObject* CurrentCenterItem;

	/** @brief Clears all the nodes and connections from the tree. */
	void ClearTree();

	/**
	 * @brief Creates a widget for the given node interface and adds it to the tree.
	 *
	 * @param NodeInterface The node interface for which to create the widget.
	 * @param OutCanvasSlot An output parameter that will hold the canvas slot of the created widget,
	 *        which can be used to set its position in the tree.
	 */
	UUserWidget* CreateWidgetForNode(
		const IDkTreeNodeInterface* NodeInterface,
		UCanvasPanelSlot*&          OutCanvasSlot) const;

	/**
	 * @brief Draws the stream of nodes connected to the start node in either the upper or lower direction.
	 *
	 * @param bUpperStream Whether to draw the upper or lower stream.
	 * @param StartNodeInterface The interface of the start node.
	 * @param StartNodeWidget The widget representing the start node.
	 * @param StartNodeDepth The depth of the start node.
	 * @param NextLeafXPosition The X position for the next leaf node.
	 * @param OutStreamSlots The array to hold the canvas slots of the drawn nodes.
	 */
	void DrawStream(
		bool						bUpperStream,
		const IDkTreeNodeInterface* StartNodeInterface,
		UUserWidget*				StartNodeWidget,
		UCanvasPanelSlot*			StartNodeCanvasSlot,
		int							StartNodeDepth,
		float&						NextLeafXPosition,
		TArray<UCanvasPanelSlot*>&	OutStreamSlots
	);

// ----------------------------------------------------------------------------
//						Node Layout
// ----------------------------------------------------------------------------

private:

	/** @brief The size of each node in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D NodeSize{ FVector2D{60.f} };

	/** @brief The gap between nodes in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D NodeGap{ FVector2D{16.f /* Horizontal spacing */, 30.f /* Vertical distance */}};

// ----------------------------------------------------------------------------
//						Connection Lines
// ----------------------------------------------------------------------------

private:

	/** @brief The color of the lines connecting the nodes in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FLinearColor ConnectionLineColor{ .8f, .8f, .8f, 1.f }; // White-ish

	/** @brief The thickness of the lines connecting the nodes in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	float ConnectionLineThickness{ 3.f };

	/** @brief The offset from the center of the source node to the point where the connection line starts. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D SourceNodeConnectionOffset{
		FVector2D{.5f /* Horizontally middle */, .9f /* Vertical: from the bottom of the source node */}
	};

	/** @brief The offset from the center of the destination node to the point where the connection line ends. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D DestinationNodeConnectionOffset{
		FVector2D{.5f /* Horizontally middle */, .1f /* Vertical: from the top of the target node */}
	};

	/**
	 * @brief The direction which the connection line deviates from the straight line upon leaving the source node.
	 *
	 * Used to create a curve in the connection line for better aesthetics.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D SourceNodeDirection{ FVector2D{0.f, 90.f} };

	/**
	 * @brief The direction which the connection line deviates from the straight line upon approaching the destination node.
	 *
	 * Used to create a curve in the connection line for better aesthetics.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D DestinationNodeDirection{ FVector2D{0.f, 90.f} };

	/** @brief Creates a connection line between the source and destination widgets. */
	void CreateConnectionLine(UUserWidget* SourceWidget, UUserWidget* DestinationWidget) const;

// ----------------------------------------------------------------------------
//						Center Node Highlight
// ----------------------------------------------------------------------------

public:

	/** @brief Whether the center (currently selected) node is highlighted. */
	bool IsCenterNodeHighlightEnabled() const { return bHighlightCenterNode; }

	/** @brief The highlight style used for the center node, so the same look can be reused elsewhere (e.g. the shop). */
	const FDkHighlightBorderStyle& GetCenterNodeHighlightStyle() const { return CenterNodeHighlightStyle; }

private:

	/** @brief Whether to draw a highlight border around the center (currently selected) node. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree|Center Highlight")
	bool bHighlightCenterNode{ true };

	/** @brief The style (color, thickness, corner radii, padding) of the highlight drawn around the center node. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree|Center Highlight", meta = (EditCondition = "bHighlightCenterNode"))
	FDkHighlightBorderStyle CenterNodeHighlightStyle;

	/**
	 * @brief Creates the center node widget along with a highlight border to draw the user's attention.
	 *
	 * The node widget itself is created as a normal, direct child of the canvas (so the connection
	 * splines keep anchoring to its geometry), while the highlight is added as a separate sibling
	 * that frames the node from behind.
	 *
	 * @param NodeInterface The node interface for which to create the widget.
	 * @param OutCanvasSlot Output parameter holding the canvas slot of the node widget,
	 *        used to position the center node in the tree.
	 * @return The node widget (not the highlight border), so callers can anchor connection lines to it.
	 */
	UUserWidget* CreateHighlightedCenterNodeWidget(
		const IDkTreeNodeInterface* NodeInterface,
		UCanvasPanelSlot*&          OutCanvasSlot) const;

};
