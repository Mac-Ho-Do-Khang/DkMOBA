#include "GAS/DkAbilitySystemComponent.h"

void UDkAbilitySystemComponent::ApplyInitialEffects()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	for (const TSubclassOf<UGameplayEffect>& Effect : InitialEffects)
	{
		if (Effect)
		{
			FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingSpec(Effect, 1, MakeEffectContext());
			ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
		}
	}
}

void UDkAbilitySystemComponent::GrantInitialAbilities()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	for (const TSubclassOf<UGameplayAbility>& Ability : ActiveAbilities)
	{
		if (Ability)
		{
			GiveAbility(FGameplayAbilitySpec(Ability, 0 /* not learned yet */, -1, nullptr));
		}
	}

	for (const TSubclassOf<UGameplayAbility>& Ability : BasicAbilities)
	{
		if (Ability)
		{
			GiveAbility(FGameplayAbilitySpec(Ability, 1 /* already learned */, -1, nullptr));
		}
	}
}
