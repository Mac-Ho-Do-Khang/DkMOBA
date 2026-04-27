#include "GAS/DkAbilitySystemStatics.h"

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackAbilityTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack");
}
