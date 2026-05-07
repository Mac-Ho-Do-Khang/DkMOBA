#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkOverHeadStatsGaugeWidget.generated.h"

class UAbilitySystemComponent;
class UDkValueGaugeWidget;

/**
 * @brief Overhead widget displaying a character's current health and mana bars above their head.
 */
UCLASS()
class UDkOverHeadStatsGaugeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Configure the widget with the given ability system component */
	void ConfigureWithASC(UAbilitySystemComponent* AbilitySystemComponent);

private:

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	UDkValueGaugeWidget* HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	UDkValueGaugeWidget* ManaGauge;
	
};
