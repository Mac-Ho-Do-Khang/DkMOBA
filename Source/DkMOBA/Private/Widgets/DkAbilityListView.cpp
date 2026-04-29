#include "Widgets/DkAbilityListView.h"
#include "Abilities/GameplayAbility.h"
#include "Widgets/DkAbilityGaugeWidget.h"

void UDkAbilityListView::ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& AbilityBindings)
{
	OnEntryWidgetGenerated().AddUObject(this, &UDkAbilityListView::OnAbilityGaugeGenerated);

	for (const TPair<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& AbilityInputBinding : AbilityBindings)
	{
		EDkAbilityInputID InputID{ AbilityInputBinding.Key };
		TSubclassOf<UGameplayAbility> AbilityClass{ AbilityInputBinding.Value };
		AddItem(AbilityClass.GetDefaultObject());
	}
}

const FDkAbilityWidgetData* UDkAbilityListView::FindWidgetDataForAbility(TSubclassOf<UGameplayAbility> AbilityClass) const
{
	if (!AbilityWidgetDataTable)
	{
		return nullptr;
	}

	for (const TPair<FName, uint8*>& Row : AbilityWidgetDataTable->GetRowMap())
	{
		const FDkAbilityWidgetData* WidgetData{ AbilityWidgetDataTable->FindRow<FDkAbilityWidgetData>(Row.Key, "") };
		if (WidgetData && WidgetData->AbilityClass == AbilityClass)
		{
			return WidgetData;
		}
	}

	return nullptr;
}

void UDkAbilityListView::OnAbilityGaugeGenerated(UUserWidget& Widget)
{
	if (UDkAbilityGaugeWidget* AbilityGaugeWidget{ Cast<UDkAbilityGaugeWidget>(&Widget) })
	{
		AbilityGaugeWidget->ConfigureWithWidgetData(
			FindWidgetDataForAbility(AbilityGaugeWidget->GetListItem<UGameplayAbility>()->GetClass())
		);
	}
}
