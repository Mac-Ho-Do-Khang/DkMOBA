#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h" // To be used as the entry widget of `UDkAbilityListView`
#include "GameplayAbilitySpecHandle.h"
#include "GameplayEffectTypes.h"

#include "DkAbilityGaugeWidget.generated.h"

class UAbilitySystemComponent;
class UDkAbilityTooltipWidget;
class UGameplayAbility;
class UImage;
class UTextBlock;
struct FGameplayAbilitySpec;

/**
 * @brief Defines the data structure for configuring the display of an ability in the ability gauge widget. 
 * 
 * To be used as a row in a data table that maps ability classes to their corresponding display data.
 */
USTRUCT(BlueprintType)
struct FDkAbilityWidgetData : public FTableRowBase
{
	GENERATED_BODY()

	/** @brief The class of the ability associated with this widget data. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<UGameplayAbility> AbilityClass;

	/** @brief The display name of the ability. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName AbilityName;

	/** @brief The icon texture for the ability. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UTexture2D> AbilityIconTexture;

	/** @brief The description text for the ability, used for tooltips or detailed information displays. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText AbilityDescription;
};

/**
 * @brief List-entry widget that displays an ability's icon, level, and castability state.
 *
 * Implements `IUserObjectListEntry` to integrate with `UDkAbilityListView` and updates
 * its material parameters to reflect the current ability state.
 */
UCLASS()
class UDkAbilityGaugeWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()

public:

	/** @brief Override to perform any necessary setup when the widget is constructed. */
	virtual void NativeConstruct() override;

	/** @brief Override to update the widget's display based on the assigned ability item. */
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	/** @brief Configures the widget's display based on the provided widget data. */
	void ConfigureWithWidgetData(const FDkAbilityWidgetData* WidgetData);

private:

	/** @brief The name of the material parameter used to set the ability icon texture. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName IconMaterialParameterName{ "AbilityIcon" };

	/** @brief The name of the material parameter used to set the ability level. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName AbilityLevelParameterName{ "AbilityLevel" };

	/** 
	 * @brief The name of the material parameter used to indicate whether the ability is currently 
	 * castable (e.g., learnt or not, enough resources to cast, etc.). 
	 *
	 * Pass as a value of 1 for true and 0 for false.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName AbilityCastableParameterName{ "AbilityCastable" };

	/** @brief The name of the material parameter used to show how many upgrade points are available. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName AbilityUpgradePointsAvailableParameterName{ "AbilityUpgradePointsAvailable" };

	/** 
	 * @brief The name of the material parameter used to set the cooldown progress of the ability icon.
	 *
	 * Pass as a value between 0 (just used) and 1 (fully available).
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName CooldownProgressMaterialParameterName{ "AbilityCooldownPercent" };

	/** @brief The image widget that displays the ability icon. */
	UPROPERTY(meta = (BindWidget))
	UImage* AbilityIcon;

	/** @brief The text block widget that displays the cooldown counter. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityCooldownCounterText;

	/** @brief The text block widget that displays the cooldown duration. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityCooldownDurationText;

	/** @brief The text block widget that displays the ability cost. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityCostText;

	/** @brief The image widget that displays the ability level gauge (current level / max level). */
	UPROPERTY(meta = (BindWidget))
	UImage* AbilityLevelGauge;

	/** 
	 * @brief Cached pointer to the class default object of the ability associated with this widget
	 * 
	 * Used for retrieving static information about the ability such as cooldown duration and cost. 
	 */
	UPROPERTY()
	UGameplayAbility* AbilityCDO;

	/** @brief Callback function that is called when an ability is committed by the owning player. */
	UFUNCTION()
	void OnAbilityCommitted(UGameplayAbility* CommittedAbility);

	/** @brief Callback function that is called when an ability spec associated with this widget is marked dirty due to level up */
	UFUNCTION()
	void OnAbilitySpecDirtied(const FGameplayAbilitySpec& DirtiedSpec);

	/** 
	 * @brief Callback function that is called when the upgrade points attribute changes, 
	 * used to update the display of available upgrade points for the ability. 
	 */
	void OnUpgradePointsChanged(const FOnAttributeChangeData& ChangedData);

	/** 
	 * @brief Callback function that is called when the mana attribute changes, 
	 * used to update the display of whether the ability can currently be casted based on available mana. 
	 */
	void OnManaChanged(const FOnAttributeChangeData& ChangedData);

	/** @brief Updates the display of whether the ability can currently be casted. */
	void UpdateCanAbilityBeCasted();

	/** @brief The interval at which the cooldown display is updated while an ability is on cooldown. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	float CooldownUpdateInterval{ 0.1f };

	/** @brief Updates the cooldown display based on the remaining cooldown time and total cooldown duration. */
	void StartCooldownDisplay(float CooldownTimeRemaining, float CooldownDuration);

	/** @brief Cached cooldown duration for the currently displayed ability, used for calculating cooldown progress. */
	float CachedAbilityCooldownDuration;
	
	/** @brief Cached cooldown time remaining for the currently displayed ability, used for calculating cooldown progress. */
	float CachedAbilityCooldownTimeRemaining;

	/** @brief Timer handle for updating the cooldown display at regular intervals while an ability is on cooldown. */
	FTimerHandle CooldownUpdateTimerHandle;

	/** @brief Timer handle for handling the end of an ability's cooldown period. */
	FTimerHandle CooldownTimerHandle;

	/** @brief Callback function that is called when the cooldown period for the displayed ability has finished. */
	void OnAbilityCooldownFinished();

	/** @brief Updates the cooldown display based on the remaining cooldown time and total cooldown duration. */
	void UpdateCooldownDisplay();

	/** @brief Number formatting options for displaying cooldown time remaining as a whole number. */
	FNumberFormattingOptions CooldownWholeFormattingOptions;

	/** @brief Number formatting options for displaying cooldown time remaining with one decimal place. */
	FNumberFormattingOptions CooldownOneDecimalsFormattingOptions;

	/** 
	 * @brief Cached pointer to the ability system component of the owning player
	 * 
	 * Used for retrieving cooldown information and binding to ability events. 
	 */
	const UAbilitySystemComponent* OwnerAbilitySystemComponent;

	/** 
	 * @brief Cached pointer to the gameplay ability spec associated with the currently displayed ability, 
	 * 
	 * Used for retrieving cooldown information and binding to ability events. 
	 */
	FGameplayAbilitySpecHandle CachedAbilitySpecHandle;

	/** @brief Retrieves the gameplay ability spec from based on the currently displayed ability. */
	const FGameplayAbilitySpec* GetAbilitySpec();

	/** @brief Whether the ability associated with this widget has been learnt by the owning player. */
	bool bIsAbilityLearnt{ false };

	/** @brief The class of the tooltip widget to be displayed when hovering over the ability icon. */
	UPROPERTY(EditDefaultsOnly, Category = "Tooltip")
	TSubclassOf<UDkAbilityTooltipWidget> AbilityTooltipWidgetClass;

	/** @brief Creates and displays the tooltip widget for the currently displayed ability. */
	void CreateTooltipWidget(const FDkAbilityWidgetData* AbilityWidgetData);

};
