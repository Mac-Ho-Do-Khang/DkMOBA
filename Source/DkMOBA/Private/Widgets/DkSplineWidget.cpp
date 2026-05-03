#include "Widgets/DkSplineWidget.h"

int32 UDkSplineWidget::NativePaint(
	const FPaintArgs&        Args,
	const FGeometry&         AllottedGeometry,
	const FSlateRect&        MyCullingRect,
	FSlateWindowElementList& OutDrawElements,
	int32                    LayerId,
	const FWidgetStyle&      InWidgetStyle,
	bool                     bParentEnabled) const 
{
	LayerId = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);

	FVector2D StartPosition{ TestStartPosition }, EndPositon{ TestEndPosition };

	if (StartWidget && EndWidget)
	{
		StartPosition = StartWidget->GetCachedGeometry().GetLocalPositionAtCoordinates(StartPortLocalCoordinates);
		EndPositon = EndWidget->GetCachedGeometry().GetLocalPositionAtCoordinates(EndPortLocalCoordinates);
	}

	// Draw the spline between the start and end positions
	FSlateDrawElement::MakeSpline(
		OutDrawElements,
		++LayerId,
		AllottedGeometry.ToPaintGeometry(),
		StartPosition,
		StartPortDirection,
		EndPositon,
		EndPortDirection,
		SplineThickness,
		ESlateDrawEffect::None,
		SplineColor
	);

	return LayerId;
}

void UDkSplineWidget::SetUpSpline(
	const UUserWidget* InStartWidget,
	const UUserWidget* InEndWidget,
	const FVector2D&   InStartPortLocalCoordinates,
	const FVector2D&   InEndPortLocalCoordinates,
	const FVector2D&   InStartPortLocalDirection,
	const FVector2D&   InEndPortLocalDirection)
{
	StartWidget = InStartWidget;
	EndWidget = InEndWidget;
	StartPortLocalCoordinates = InStartPortLocalCoordinates;
	EndPortLocalCoordinates = InEndPortLocalCoordinates;
	StartPortDirection = InStartPortLocalDirection;
	EndPortDirection = InEndPortLocalDirection;
}

void UDkSplineWidget::SetSplineStyle(const FLinearColor& InSplineColor, float InThickness)
{
	SplineColor = InSplineColor;
	SplineThickness = InThickness;
}
