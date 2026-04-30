#include "Widgets/DkGameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GAS/DkAbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "Widgets/DkAbilityListView.h"
#include "Widgets/DkValueGaugeWidget.h"

void UDkGameplayWidget::NativeConstruct()
{
	Super::NativePreConstruct();

	OwnerAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());

	if (OwnerAbilitySystemComponent)
	{
		// Bind the health gauge to health-related attributes
		HealthGauge->SetValueAndBindToGameplayAttribute(
			OwnerAbilitySystemComponent,
			FGameplayAttribute(UDkAttributeSet::GetHealthAttribute()),
			FGameplayAttribute(UDkAttributeSet::GetMaxHealthAttribute())
		);

		// Bind the mana gauge to mana-related attributes
		ManaGauge->SetValueAndBindToGameplayAttribute(
			OwnerAbilitySystemComponent,
			FGameplayAttribute(UDkAttributeSet::GetManaAttribute()),
			FGameplayAttribute(UDkAttributeSet::GetMaxManaAttribute())
		);
	}
}

void UDkGameplayWidget::ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> AbilitiesBindings)
{
	AbilityListView->ConfigureAbilitiesDisplay(AbilitiesBindings);
}
