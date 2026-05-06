#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayEffectTypes.h"

#include "DkLevelGaugeWidget.generated.h"

class UAbilitySystemComponent;
class UImage;
class UTextBlock;

/**
 * 
 */
UCLASS()
class UDkLevelGaugeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Called when the widget is constructed. */
	virtual void NativeConstruct() override;

private:

	/** @brief The image widget representing the level progress bar. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> LevelProgressBar;

	/** @brief The text block widget representing the level text. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	/** @brief The name of the material parameter that controls the percentage of the level progress bar. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName PercentParameterName = "LevelProgressPercent";

	/** @brief The formatting options for the percentage value displayed in the level text. */
	FNumberFormattingOptions LevelFormattingOptions;

	/** @brief The ability system component of the owning player, used to access the level gauge attributes. */
	const UAbilitySystemComponent* OwnerAbilitySystemComponent{};

	/** @brief Callback function that is called when the level gauge attribute changes. */
	void OnLevelGaugeChanged(const FOnAttributeChangeData& Data);

};
