#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "DkGMMC_BasicAttackDamage.generated.h"

/**
 * @brief Gameplay Mod Magnitude Calculation that computes basic attack damage after applying armor reduction.
 */
UCLASS()
class UDkGMMC_BasicAttackDamage : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:

	UDkGMMC_BasicAttackDamage();

	/** @brief The return value of this function will be used as the base magnitude used by the gameplay effect. */
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

private:

	FGameplayEffectAttributeCaptureDefinition DamageCaptureDef;

	FGameplayEffectAttributeCaptureDefinition ArmorCaptureDef;
	
};
