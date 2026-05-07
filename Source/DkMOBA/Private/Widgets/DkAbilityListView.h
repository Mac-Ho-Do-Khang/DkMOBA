#pragma once

#include "CoreMinimal.h"
#include "Components/ListView.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkAbilityListView.generated.h"

class UGameplayAbility;
struct FDkAbilityWidgetData;

/**
 * @brief List view widget that populates and displays a set of ability gauge entries.
 *
 * Resolves each ability class to its corresponding display data from a data table
 * and configures each generated `UDkAbilityGaugeWidget` entry accordingly.
 */
UCLASS()
class UDkAbilityListView : public UListView
{
	GENERATED_BODY()

public:

	/** @brief Configures the ability list view to display the abilities bound to the specified input IDs. */
	void ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& AbilityBindings);

private:

	/** @brief Data table containing the widget data for each ability. */
	UPROPERTY(EditAnywhere, Category = "Data")
	UDataTable* AbilityWidgetDataTable;

	/** @brief Finds the widget data associated with the specified ability class. */
	const FDkAbilityWidgetData* FindWidgetDataForAbility(TSubclassOf<UGameplayAbility> AbilityClass) const;

	/** @brief Callback function that is called when a new entry widget is generated for an ability item. */
	void OnAbilityGaugeGenerated(UUserWidget& Widget);

};
