#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkGameplayWidget.generated.h"

class UDkValueGaugeWidget;

/**
 * 
 */
UCLASS()
class UDkGameplayWidget : public UUserWidget
{
	GENERATED_BODY()
	
private:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> HealthGauge;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> ManaGauge;

};
