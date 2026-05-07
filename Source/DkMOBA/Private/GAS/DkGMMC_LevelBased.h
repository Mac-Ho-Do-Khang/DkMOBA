#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "DkGMMC_LevelBased.generated.h"

/**
 * @brief Gameplay Mod Magnitude Calculation that scales an attribute's value based on the owner's
 * level and a configurable growth rate attribute.
 */
UCLASS()
class UDkGMMC_LevelBased : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:

	UDkGMMC_LevelBased();

	/** @brief The return value of this function will be used as the base magnitude used by the gameplay effect. */
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

private:

	UPROPERTY(EditDefaultsOnly)
	FGameplayAttribute AttributeGrowthRate;

	FGameplayEffectAttributeCaptureDefinition LevelCaptureDef;
	
};
