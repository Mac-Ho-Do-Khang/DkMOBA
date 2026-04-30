#include "GAS/DkPrimaryDA_AbilitySystemGenerics.h"

FRealCurve* UDkPrimaryDA_AbilitySystemGenerics::GetExperienceCurve() const
{
	return ExperienceCurveTable ? 
		ExperienceCurveTable->FindCurve(ExperienceNeededForLevelRowName, "") : nullptr;
}
