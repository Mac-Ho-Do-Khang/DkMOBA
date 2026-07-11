#include "Widgets/DkValueGaugeWidget.h"

#include "AbilitySystemComponent.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UDkValueGaugeWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (GaugeBar)
	{
		GaugeBar->SetFillColorAndOpacity(BarColor);
		GaugeBar->SetVisibility(bShowGaugeBar ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}

	if (ValueText)
	{
		FSlateFontInfo FontInfo{ ValueText->Font };
		FontInfo.Size = ValueTextSize;
		ValueText->SetFont(FontInfo);

		ValueText->SetVisibility(bShowValueText ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	}
}

void UDkValueGaugeWidget::SetValue(float NewValue, float MaxValue)
{
	CachedValue = NewValue;
	CachedMaxValue = MaxValue;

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

void UDkValueGaugeWidget::SetValueAndBindToGameplayAttribute(
	UAbilitySystemComponent* AbilitySystemComponent,
	const FGameplayAttribute&			Attribute,
	const FGameplayAttribute&			MaxAttribute
)
{
	if (!AbilitySystemComponent)
	{
		return;
	}

	bool bAttributeFound{ false };
	float AttributeValue{ AbilitySystemComponent->GetGameplayAttributeValue(Attribute, bAttributeFound) };
	float AttributeMaxValue{ AbilitySystemComponent->GetGameplayAttributeValue(MaxAttribute, bAttributeFound) };

	if (bAttributeFound)
	{
		SetValue(AttributeValue, AttributeMaxValue);
	}

	// Bind callbacks to attribute changes
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(
		this, &UDkValueGaugeWidget::OnValueChanged
	);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MaxAttribute).AddUObject(
		this, &UDkValueGaugeWidget::OnMaxValueChanged
	);
}

void UDkValueGaugeWidget::SetBarColor(const FLinearColor& NewColor)
{
	BarColor = NewColor;

	if (GaugeBar)
	{
		GaugeBar->SetFillColorAndOpacity(BarColor);
	}
}

void UDkValueGaugeWidget::OnValueChanged(const FOnAttributeChangeData& ChangedData)
{
	SetValue(ChangedData.NewValue, CachedMaxValue);
}

void UDkValueGaugeWidget::OnMaxValueChanged(const FOnAttributeChangeData& ChangedData)
{
	SetValue(CachedValue, ChangedData.NewValue);
}
