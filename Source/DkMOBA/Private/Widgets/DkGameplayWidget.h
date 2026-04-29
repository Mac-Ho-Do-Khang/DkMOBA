#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkGameplayWidget.generated.h"

class UAbilitySystemComponent;
class UDkAbilityListView;
class UDkValueGaugeWidget;
class UGameplayAbility;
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

	/** @brief Configures the widget to display the specified abilities' information. */
	void ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> AbilitiesBindings);
	
private:

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> ManaGauge;

	/** @brief List view widget for displaying the player's abilities */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkAbilityListView> AbilityListView;

	/** @brief Cached reference to the owning pawn's ability system component */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> OwnerAbilitySystemComponent;

};
