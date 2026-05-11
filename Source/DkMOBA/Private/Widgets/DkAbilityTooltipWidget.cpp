#include "Widgets/DkAbilityTooltipWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UDkAbilityTooltipWidget::SetAbilityInformation(
	const FName& InAbilityName,
	const FText& InAbilityDescription,
	UTexture2D*  InAbilityIconTexture,
	float        InAbilityCooldown,
	float        InAbilityManaCost)
{
	AbilityName->SetText(FText::FromName(InAbilityName));
	AbilityDescription->SetText(InAbilityDescription);
	AbilityIcon->SetBrushFromTexture(InAbilityIconTexture);

	FNumberFormattingOptions NumberFormattingOptions;
	NumberFormattingOptions.SetMinimumFractionalDigits(0);
	AbilityCooldown->SetText(FText::AsNumber(InAbilityCooldown, &NumberFormattingOptions));
	AbilityManaCost->SetText(FText::AsNumber(InAbilityManaCost, &NumberFormattingOptions));
}