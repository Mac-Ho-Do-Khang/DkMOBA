#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AttributeSet.h"
#include "GameplayEffectTypes.h"

#include "DkValueGaugeWidget.generated.h"

class UAbilitySystemComponent;
class UProgressBar;
class UTextBlock;
/**
 * @brief Widget displaying a value and its maximum as a progress bar and optional text label.
 *
 * Can be driven manually via `SetValue` or automatically by binding to two gameplay
 * attributes (current and maximum) on an Ability System Component.
 */
UCLASS()
class UDkValueGaugeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Native pre-construct override */
	virtual void NativePreConstruct() override;

	/** @brief Set the value of the gauge
	 *
	 * @param NewValue The new value to set
	 * @param MaxValue The maximum value of the gauge
	 */
	void SetValue(float NewValue, float MaxValue);

	/** @brief Set the gauge value and bind callbacks to a specific attribute changes
	 *
	 * @param AbilitySystemComponent The ability system component to bind to
	 * @param Attribute				 The attribute to bind to
	 * @param AttributeMaxValue		 The attribute representing the maximum value (optional)
	 */
	void SetValueAndBindToGameplayAttribute(
		UAbilitySystemComponent* AbilitySystemComponent,
		const FGameplayAttribute&			Attribute,
		const FGameplayAttribute&			MaxAttribute
	);

	/** @brief Set the fill color of the gauge bar at runtime
	 *
	 * @param NewColor The new color to apply to the progress bar fill
	 */
	void SetBarColor(const FLinearColor& NewColor);

private:

	/** @brief The color of the gauge bar */
	UPROPERTY(EditAnywhere, Category = "Visual")
	FLinearColor BarColor;

	/** @brief The size of the text displaying the value */
	UPROPERTY(EditAnywhere, Category = "Visual")
	float ValueTextSize{ 20.0f };

	/** @brief Whether to show the text displaying the current value over max value */
	UPROPERTY(EditAnywhere, Category = "Visual")
	bool bShowValueText{ true };

	/** @brief Whether to show the gauge bar */
	UPROPERTY(EditAnywhere, Category = "Visual")
	bool bShowGaugeBar{ true };

	/** @brief The progress bar widget representing the gauge */
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UProgressBar* GaugeBar;

	/** @brief The text block widget displaying the current value and max value */
	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	UTextBlock* ValueText;

	/** @brief Callback function for when the attribute value changes */
	void OnValueChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Callback function for when the attribute max value changes */
	void OnMaxValueChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Cached value of the attribute for comparison in callbacks */
	float CachedValue{ 0.0f };

	/** @brief Cached max value of the attribute for comparison in callbacks */
	float CachedMaxValue{ 0.0f };

};
