#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkAbilityTooltipWidget.generated.h"

class UImage;
class UTextBlock;

/**
 * @brief Tooltip widget that displays icon, name, description, cooldown, and mana cost for an ability.
 */
UCLASS()
class UDkAbilityTooltipWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	void SetAbilityInformation(
		const FName& InAbilityName,
		const FText& InAbilityDescription,
		UTexture2D*  InAbilityIconTexture,
		float        InAbilityCooldown,
		float        InAbilityManaCost
	);

private:

	/** @brief The name of the ability. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityName;

	/** @brief The description of the ability. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityDescription;

	/** @brief The icon of the ability. */
	UPROPERTY(meta = (BindWidget))
	UImage* AbilityIcon;
	
	/** @brief The cooldown of the ability. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityCooldown;

	/** @brief The mana cost of the ability. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* AbilityManaCost;

};
