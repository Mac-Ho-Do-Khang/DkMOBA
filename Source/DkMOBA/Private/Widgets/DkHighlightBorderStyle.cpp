#include "Widgets/DkHighlightBorderStyle.h"

FSlateBrush FDkHighlightBorderStyle::MakeBrush() const
{
	// A hollow, rounded outline so the highlight reads as a frame wrapping the highlighted widget.
	FSlateBrush Brush;
	Brush.DrawAs = ESlateBrushDrawType::RoundedBox;
	Brush.TintColor = FSlateColor{ FLinearColor::Transparent }; // Hollow center

	FSlateBrushOutlineSettings OutlineSettings;
	OutlineSettings.Color = Color;
	OutlineSettings.Width = Width;
	OutlineSettings.RoundingType = ESlateBrushRoundingType::FixedRadius;
	OutlineSettings.CornerRadii = CornerRadii;
	Brush.OutlineSettings = OutlineSettings;

	return Brush;
}
