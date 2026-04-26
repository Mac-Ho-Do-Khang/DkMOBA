#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkValueGaugeWidget.generated.h"

class UProgressBar;
class UTextBlock;
/**
 * 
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
	
private:

	/** @brief The color of the gauge bar */
	UPROPERTY(EditAnywhere, Category = "Visual")
	FLinearColor BarColor;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<UProgressBar> GaugeBar;

	UPROPERTY(VisibleAnywhere, meta = (BindWidget))
	TObjectPtr<UTextBlock> ValueText;

};
