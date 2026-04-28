#include "GAS/DkAbilitySystemStatics.h"

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackAbilityTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack");
}

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackInputPressedTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.InputPressed");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusDeadTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Dead");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusStunnedTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Stunned");
}
