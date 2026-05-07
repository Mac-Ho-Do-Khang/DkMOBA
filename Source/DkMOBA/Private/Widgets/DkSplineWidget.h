#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkSplineWidget.generated.h"

/**
 * @brief Widget that draws a Bézier spline between two anchor points for use in the item crafting tree.
 *
 * Configured with start and end widgets plus local port coordinates and tangent
 * directions, and rendered using the Slate paint API each frame.
 */
UCLASS()
class UDkSplineWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Override to draw the spline. */
	virtual int32 NativePaint(
		const FPaintArgs&        Args, 
		const FGeometry&         AllottedGeometry,
		const FSlateRect&        MyCullingRect, 
		FSlateWindowElementList& OutDrawElements, 
		int32                    LayerId, 
		const FWidgetStyle&      InWidgetStyle, 
		bool                     bParentEnabled) const override;

	/** @brief Set up the spline with the given parameters. */
	void SetUpSpline(
		const UUserWidget* InStartWidget,
		const UUserWidget* InEndWidget,
		const FVector2D&   InStartPortLocalCoordinates,
		const FVector2D&   InEndPortLocalCoordinates,
		const FVector2D&   InStartPortLocalDirection,
		const FVector2D&   InEndPortLocalDirection
	);

	/** @brief Set the style of the spline. */
	void SetSplineStyle(const FLinearColor& StartColor, float InThickness);

private:

	/** @brief The start widget of the spline. */
	UPROPERTY()
	const UUserWidget* StartWidget;

	/** @brief The end widget of the spline. */
	UPROPERTY()
	const UUserWidget* EndWidget;

	/** @brief The local coordinates of the start port. */
	FVector2D StartPortLocalCoordinates;

	/** @brief The local coordinates of the end port. */
	FVector2D EndPortLocalCoordinates;

	/** @brief The local direction of the start port, used to curve the spline. */
	UPROPERTY(EditAnywhere, Category = "Spline")
	FVector2D StartPortDirection;

	/** @brief The local direction of the end port, used to curve the spline. */
	UPROPERTY(EditAnywhere, Category = "Spline")
	FVector2D EndPortDirection;

	/** @brief The color of the spline. */
	UPROPERTY(EditAnywhere, Category = "Visual")
	FLinearColor SplineColor{ FLinearColor::White };

	/** @brief The thickness of the spline. */
	UPROPERTY(EditAnywhere, Category = "Visual")
	float SplineThickness{ 3.f };
	
	UPROPERTY(EditAnywhere, Category = "Spline")
	FVector2D TestStartPosition;

	UPROPERTY(EditAnywhere, Category = "Spline")
	FVector2D TestEndPosition{ FVector2D{100.f, 100.f} };

};
