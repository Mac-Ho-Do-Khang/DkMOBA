#include "Widgets/DkOverHeadStatsGaugeWidget.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "Widgets/DkValueGaugeWidget.h"

void UDkOverHeadStatsGaugeWidget::ConfigureWithASC(TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent)
{
	HealthGauge->SetValueAndBindToGameplayAttribute(
		AbilitySystemComponent,
		FGameplayAttribute(UDkAttributeSet::GetHealthAttribute()),
		FGameplayAttribute(UDkAttributeSet::GetMaxHealthAttribute())
	);

	ManaGauge->SetValueAndBindToGameplayAttribute(
		AbilitySystemComponent,
		FGameplayAttribute(UDkAttributeSet::GetManaAttribute()),
		FGameplayAttribute(UDkAttributeSet::GetMaxManaAttribute())
	);
}
