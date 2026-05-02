#include "GAS/DkGameplayAbilityTypes.h"

FDkGenericDamageEffectDef::FDkGenericDamageEffectDef()
	: DamageEffectClass{ nullptr }
	, PushVelocity{ FVector::ZeroVector }
{
}

FDkPlayerBaseStats::FDkPlayerBaseStats()
	: CharacterClass{ nullptr }
	, Strength{}
	, Intelligence{}
	, StrengthGrowthRate{}
	, IntelligenceGrowthRate{}
	, BaseMaxHealth{}
	, BaseMaxMana{}
	, BaseDamage{}
	, BaseArmor{}
	, BaseMoveSpeed{}
{
}
