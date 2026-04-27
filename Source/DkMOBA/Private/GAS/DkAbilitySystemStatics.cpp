#include "GAS/DkAbilitySystemStatics.h"

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackAbilityTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusDeadTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Dead");
}
