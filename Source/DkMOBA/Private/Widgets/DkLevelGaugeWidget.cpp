#include "Widgets/DkLevelGaugeWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "GAS/DkPlayerAttributeSet.h"

void UDkLevelGaugeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	LevelFormattingOptions.SetMaximumFractionalDigits(0);

	APawn* OwnerPawn{ GetOwningPlayerPawn() };
	if (!OwnerPawn)
	{
		return;
	}

	UAbilitySystemComponent* OwnerASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerPawn) };
	if (!OwnerASC)
	{
		return;
	}
	OwnerAbilitySystemComponent = OwnerASC;

	OwnerASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetExperienceAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);
	OwnerASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetNextLevelExperienceAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);
	OwnerASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetPrevLevelExperienceAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);
	OwnerASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetLevelAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);

	OnLevelGaugeChanged(FOnAttributeChangeData{}); // Initialize the level gauge display with the current attribute values.
}

void UDkLevelGaugeWidget::OnLevelGaugeChanged(const FOnAttributeChangeData& Data)
{
	bool bAttributesFound{};
	float CurrentExperience{ OwnerAbilitySystemComponent->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetExperienceAttribute(), bAttributesFound) };
	float NextLevelExperience{ OwnerAbilitySystemComponent->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetNextLevelExperienceAttribute(), bAttributesFound) };
	float PrevLevelExperience{ OwnerAbilitySystemComponent->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetPrevLevelExperienceAttribute(), bAttributesFound) };
	float CurrentLevel{ OwnerAbilitySystemComponent->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetLevelAttribute(), bAttributesFound) };
	if (!bAttributesFound)
	{
		return;
	}

	LevelText->SetText(FText::AsNumber(CurrentLevel, &LevelFormattingOptions));

	float CurrentLevelExperienceProgress{ CurrentExperience - PrevLevelExperience };
	float NextLevelExperienceProgress{ NextLevelExperience - PrevLevelExperience };
	float ExperienceProgressPercent{ NextLevelExperienceProgress > 0.f ? CurrentLevelExperienceProgress / NextLevelExperienceProgress : 1.f };

	if (LevelProgressBar)
	{
		LevelProgressBar->GetDynamicMaterial()->SetScalarParameterValue(PercentParameterName, ExperienceProgressPercent);
	}
}
