#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "DkInventoryItemDragDropOperation.generated.h"

class UDkInventoryItemWidget;
class UDkItemWidget;

/**
 * 
 */
UCLASS()
class UDkInventoryItemDragDropOperation : public UDragDropOperation
{
	GENERATED_BODY()

public:

	/** @brief Sets the inventory item widget being dragged and initializes the visual representation of the dragged item. */
	void SetDraggedItem(UDkInventoryItemWidget* DraggedItemWidget);

private:

	/** @brief The class of the widget to use for the visual representation of the dragged item. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	TSubclassOf<UDkItemWidget> DraggedItemVisualClass;
	
};
