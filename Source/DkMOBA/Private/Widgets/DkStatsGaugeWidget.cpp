#include "Widgets/DkStatsGaugeWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UDkStatsGaugeWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	AttributeIcon->SetBrushFromTexture(AttributeIconTexture);
}

void UDkStatsGaugeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	AttributeValueFormatOptions.MaximumFractionalDigits = 0;

	APawn* OwnerPlayerPawn{ GetOwningPlayerPawn() };

	if (!OwnerPlayerPawn)
	{
		return;
	}

	UAbilitySystemComponent* OwnerASC{
		UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerPlayerPawn)
	};
	if (OwnerASC)
	{
		bool bAttributeFound{};
		float AttributeValue{ OwnerASC->GetGameplayAttributeValue(Attribute, bAttributeFound) };
		if (bAttributeFound)
		{
			SetAttributeValue(AttributeValue);
		}
		OwnerASC->GetGameplayAttributeValueChangeDelegate(Attribute)
			.AddUObject(this, &UDkStatsGaugeWidget::OnAttributeValueChanged);
	}
}

void UDkStatsGaugeWidget::SetAttributeValue(float NewValue)
{
	AttributeText->SetText(FText::AsNumber(NewValue, &AttributeValueFormatOptions));
}

void UDkStatsGaugeWidget::OnAttributeValueChanged(const FOnAttributeChangeData& Data)
{
	SetAttributeValue(Data.NewValue);
}
