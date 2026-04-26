#include "Widgets/DkValueGaugeWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UDkValueGaugeWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (GaugeBar)
	{
		GaugeBar->SetFillColorAndOpacity(BarColor);
	}
}

void UDkValueGaugeWidget::SetValue(float NewValue, float MaxValue)
{
	// Update the progress bar percentage
	if (GaugeBar)
	{
		float Percent = (MaxValue > 0) ? (NewValue / MaxValue) : 0.0f;
		GaugeBar->SetPercent(Percent);
	}

	// Update the text to show the current value and max value
	if (ValueText)
	{
		// Format the numbers without decimal places
		FNumberFormattingOptions NumberFormatOptions{ FNumberFormattingOptions().SetMaximumFractionalDigits(0) };

		ValueText->SetText(
			FText::Format(
				FTextFormat::FromString("{0} / {1}"),
				FText::AsNumber(NewValue, &NumberFormatOptions),
				FText::AsNumber(MaxValue, &NumberFormatOptions)
			)
		);
	}
}