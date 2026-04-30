#include "GAS/DkGMMC_BasicAttackDamage.h"
#include "GAS/DkAttributeSet.h"

UDkGMMC_BasicAttackDamage::UDkGMMC_BasicAttackDamage()
{
	DamageCaptureDef.AttributeToCapture = UDkAttributeSet::GetDamageAttribute();
	DamageCaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Source;

	ArmorCaptureDef.AttributeToCapture = UDkAttributeSet::GetArmorAttribute();
	ArmorCaptureDef.AttributeSource = EGameplayEffectAttributeCaptureSource::Target;

	RelevantAttributesToCapture.Add(DamageCaptureDef);
	RelevantAttributesToCapture.Add(ArmorCaptureDef);
}

float UDkGMMC_BasicAttackDamage::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	FAggregatorEvaluateParameters EvaluationParameters;
	EvaluationParameters.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvaluationParameters.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();

	float CapturedDamage{}, CapturedArmor{};
	GetCapturedAttributeMagnitude(DamageCaptureDef, Spec, EvaluationParameters, CapturedDamage);
	GetCapturedAttributeMagnitude(ArmorCaptureDef, Spec, EvaluationParameters, CapturedArmor);

	float FinalDamage{ CapturedDamage * (1 - CapturedArmor / (CapturedArmor + 100)) };
	return -FinalDamage;
}
