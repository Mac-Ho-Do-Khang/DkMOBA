#include "GAS/DkGMMC_LevelBased.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkPlayerAttributeSet.h"

UDkGMMC_LevelBased::UDkGMMC_LevelBased()
{
	LevelCaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;
	LevelCaptureDef.AttributeToCapture = UDkPlayerAttributeSet::GetLevelAttribute();
	RelevantAttributesToCapture.Add(LevelCaptureDef);
}

float UDkGMMC_LevelBased::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	UAbilitySystemComponent* OwnerASC{ Spec.GetContext().GetInstigatorAbilitySystemComponent() };
	if (!OwnerASC)
	{
		return 0.f;
	}

	float CurrentLevel{};
	FAggregatorEvaluateParameters EvaluationParams;
	EvaluationParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvaluationParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	GetCapturedAttributeMagnitude(LevelCaptureDef, Spec, EvaluationParams, CurrentLevel);

	bool bAttributeFound{};
	float AttributeGrowthRateValue{ OwnerASC->GetGameplayAttributeValue(AttributeGrowthRate, bAttributeFound) };
	if (!bAttributeFound)
	{
		return 0.f;
	}

	return (CurrentLevel - 1) * AttributeGrowthRateValue;
}
