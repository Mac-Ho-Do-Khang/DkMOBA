#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AttributeSet.h"
#include "GameplayEffectTypes.h"

#include "DkStatsGaugeWidget.generated.h"

class UImage;
class UTextBlock;

/**
 * @brief Widget that displays a single gameplay attribute's current value alongside its icon.
 *
 * Binds to the owning player's Ability System Component at construction time and
 * updates the displayed text whenever the bound attribute changes.
 */
UCLASS()
class UDkStatsGaugeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Called before the widget is constructed. */
	virtual void NativePreConstruct() override;

	/** @brief Called when the widget is constructed. */
	virtual void NativeConstruct() override;

private:

	/** @brief The image widget that displays the attribute's icon. */
	UPROPERTY(meta = (BindWidget))
	UImage* AttributeIcon;

	/** @brief The text block widget that displays the attribute's value. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AttributeText;

	/** @brief The texture to use for the attribute's icon. */
	UPROPERTY(EditAnywhere, Category = "Visual")
	UTexture2D* AttributeIconTexture;

	/** @brief The gameplay attribute that this widget represents. */
	UPROPERTY(EditAnywhere, Category = "Attribute")
	FGameplayAttribute Attribute;

	/** @brief Sets the value of the attribute and updates the widget's display. */
	void SetAttributeValue(float NewValue);

	/** @brief The formatting options for displaying the attribute's value. */
	FNumberFormattingOptions AttributeValueFormatOptions;

	/** @brief Callback function that is called when the attribute's value changes. */
	void OnAttributeValueChanged(const FOnAttributeChangeData& Data);
	
};
