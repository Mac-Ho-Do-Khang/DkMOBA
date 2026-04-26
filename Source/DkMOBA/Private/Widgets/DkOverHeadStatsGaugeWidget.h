#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkOverHeadStatsGaugeWidget.generated.h"

class UAbilitySystemComponent;
class UDkValueGaugeWidget;

/**
 * 
 */
UCLASS()
class UDkOverHeadStatsGaugeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Configure the widget with the given ability system component */
	void ConfigureWithASC(TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent);

private:

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> ManaGauge;
	
};
