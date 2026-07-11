#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GenericTeamAgentInterface.h"
#include "DkOverHeadStatsGaugeWidget.generated.h"

class UAbilitySystemComponent;
class UDkValueGaugeWidget;

/**
 * @brief Overhead widget displaying a character's current health and mana bars above their head.
 *
 * The health bar is tinted according to the owning character's team attitude relative to the
 * local player (ally vs. enemy vs. neutral), following the usual MOBA convention.
 */
UCLASS()
class UDkOverHeadStatsGaugeWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Configure the widget with the given ability system component and team attitude
	 *
	 * @param AbilitySystemComponent The ability system component driving the health/mana values
	 * @param Attitude				 The owning character's attitude relative to the local player,
	 *								 used to pick the health bar color
	 */
	void ConfigureWithASC(UAbilitySystemComponent* AbilitySystemComponent, ETeamAttitude::Type Attitude);

	/** @brief Update the health bar color to reflect the given team attitude relative to the local player */
	void SetTeamAttitude(ETeamAttitude::Type Attitude);

private:

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	UDkValueGaugeWidget* HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	UDkValueGaugeWidget* ManaGauge;

	/** @brief Health bar color when the character is an ally of the local player */
	UPROPERTY(EditAnywhere, Category = "Team Colors")
	FLinearColor FriendlyHealthColor{ FLinearColor::Green };

	/** @brief Health bar color when the character is an enemy of the local player */
	UPROPERTY(EditAnywhere, Category = "Team Colors")
	FLinearColor HostileHealthColor{ FLinearColor::Red };

	/** @brief Health bar color when the character is neutral to the local player */
	UPROPERTY(EditAnywhere, Category = "Team Colors")
	FLinearColor NeutralHealthColor{ FLinearColor(1.0f, 0.85f, 0.0f, 1.0f) };

	/** @brief Returns the configured health bar color matching the given team attitude */
	FLinearColor GetHealthColorForAttitude(ETeamAttitude::Type Attitude) const;

};
