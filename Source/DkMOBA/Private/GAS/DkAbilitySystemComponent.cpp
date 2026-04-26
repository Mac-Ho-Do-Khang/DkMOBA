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
