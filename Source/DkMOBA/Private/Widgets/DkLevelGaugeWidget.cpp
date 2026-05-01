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

	UAbilitySystemComponent* ASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerPawn) };
	if (!ASC)
	{
		return;
	}
	OwnerASC = ASC;

	ASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetExperienceAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);
	ASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetNextLevelExperienceAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);
	ASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetPrevLevelExperienceAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);
	ASC->GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetLevelAttribute())
		.AddUObject(this, &UDkLevelGaugeWidget::OnLevelGaugeChanged);

	OnLevelGaugeChanged(FOnAttributeChangeData{}); // Initialize the level gauge display with the current attribute values.
}

void UDkLevelGaugeWidget::OnLevelGaugeChanged(const FOnAttributeChangeData& Data)
{
	bool bAttributesFound{};
	float CurrentExperience{ OwnerASC->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetExperienceAttribute(), bAttributesFound) };
	float NextLevelExperience{ OwnerASC->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetNextLevelExperienceAttribute(), bAttributesFound) };
	float PrevLevelExperience{ OwnerASC->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetPrevLevelExperienceAttribute(), bAttributesFound) };
	float CurrentLevel{ OwnerASC->GetGameplayAttributeValue(UDkPlayerAttributeSet::GetLevelAttribute(), bAttributesFound) };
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
