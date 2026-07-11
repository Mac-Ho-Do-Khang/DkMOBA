#include "Widgets/DkOverHeadStatsGaugeWidget.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "Widgets/DkValueGaugeWidget.h"

void UDkOverHeadStatsGaugeWidget::ConfigureWithASC(UAbilitySystemComponent* AbilitySystemComponent, ETeamAttitude::Type Attitude)
{
	HealthGauge->SetValueAndBindToGameplayAttribute(
		AbilitySystemComponent,
		FGameplayAttribute(UDkAttributeSet::GetHealthAttribute()),
		FGameplayAttribute(UDkAttributeSet::GetMaxHealthAttribute())
	);

	ManaGauge->SetValueAndBindToGameplayAttribute(
		AbilitySystemComponent,
		FGameplayAttribute(UDkAttributeSet::GetManaAttribute()),
		FGameplayAttribute(UDkAttributeSet::GetMaxManaAttribute())
	);

	// Tint the health bar based on this character's team relationship to the local player.
	// Mana keeps the color authored on the ManaGauge widget (blue for everyone, per MOBA convention).
	SetTeamAttitude(Attitude);
}

void UDkOverHeadStatsGaugeWidget::SetTeamAttitude(ETeamAttitude::Type Attitude)
{
	if (HealthGauge)
	{
		HealthGauge->SetBarColor(GetHealthColorForAttitude(Attitude));
	}
}

FLinearColor UDkOverHeadStatsGaugeWidget::GetHealthColorForAttitude(ETeamAttitude::Type Attitude) const
{
	switch (Attitude)
	{
	case ETeamAttitude::Friendly:
		return FriendlyHealthColor;
	case ETeamAttitude::Hostile:
		return HostileHealthColor;
	case ETeamAttitude::Neutral:
	default:
		return NeutralHealthColor;
	}
}
