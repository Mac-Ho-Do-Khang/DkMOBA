#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Widgets/DkTreeNodeInterface.h"

#include "DkItemTreeWidget.generated.h"

class UCanvasPanel;
class UCanvasPanelSlot;

/**
 * 
 */
UCLASS()
class UDkItemTreeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

private:

	/** @brief The root canvas panel that contains all the nodes and connections in the tree. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> RootCanvasPanel;

	/** @brief The size of each node in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D NodeSize{ FVector2D{60.f} };

	/** @brief The gap between nodes in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FVector2D NodeGap{ FVector2D{16.f /* Horizontal spacing */, 30.f /* Vertical distance */}};
	
	/** @brief The color of the lines connecting the nodes in the tree. */
	UPROPERTY(EditDefaultsOnly, Category = "Tree")
	FLinearColor ConnectionLineColor{ .8f, .8f, .8f, 1.f };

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

	void ClearTree();

	UUserWidget* CreateWidgetForNode(const IDkTreeNodeInterface* NodeInterface, UCanvasPanelSlot*& OutCanvasSlot) const;

	void CreateConnectionLine(UUserWidget* SourceWidget, UUserWidget* DestinationWidget) const;

};
