#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkGameplayWidget.generated.h"

class UAbilitySystemComponent;
class UDkValueGaugeWidget;

/**
 * 
 */
UCLASS()
class UDkGameplayWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Native construct override */
	virtual void NativeConstruct() override;
	
private:

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> ManaGauge;

	/** @brief Cached reference to the owning pawn's ability system component */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> OwnerAbilitySystemComponent;

};
