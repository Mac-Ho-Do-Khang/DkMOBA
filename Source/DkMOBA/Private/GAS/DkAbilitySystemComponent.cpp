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

	for (const TPair<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& AbilityPair : BasicAbilitiesBindings)
	{
		if (AbilityPair.Value)
		{
			GiveAbility(FGameplayAbilitySpec(AbilityPair.Value, 0 /* not learned yet */, (int32)AbilityPair.Key, nullptr));
		}
	}

	for (const TPair<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& AbilityPair : BasicAbilitiesBindings)
	{
		if (AbilityPair.Value)
		{
			GiveAbility(FGameplayAbilitySpec(AbilityPair.Value, 1 /* already learned */, (int32)AbilityPair.Key, nullptr));
		}
	}
}
