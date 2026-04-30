#include "GAS/DkAbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "GameplayEffectTypes.h"

UDkAbilitySystemComponent::UDkAbilitySystemComponent()
{
	GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetHealthAttribute())
		.AddUObject(this, &UDkAbilitySystemComponent::OnHealthChanged);

	GenericConfirmInputID = (int32)EDkAbilityInputID::Confirm;
	GenericCancelInputID = (int32)EDkAbilityInputID::Cancel;
}

void UDkAbilitySystemComponent::ApplyInitialEffects()
{
	for (const TSubclassOf<UGameplayEffect>& Effect : InitialEffects)
	{
		if (Effect)
		{
			ServerApplyGameplayEffectToSelf(Effect);
		}
	}
}

void UDkAbilitySystemComponent::ApplyFullStatusEffects()
{
	ServerApplyGameplayEffectToSelf(FullStatusEffect);
}

void UDkAbilitySystemComponent::GrantInitialAbilities()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	for (const TPair<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& AbilityPair : ActiveAbilitiesBindings)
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

const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& UDkAbilitySystemComponent::GetActiveAbilitiesBindings() const
{
	return ActiveAbilitiesBindings;
}

void UDkAbilitySystemComponent::ServerApplyGameplayEffectToSelf(TSubclassOf<UGameplayEffect> GameplayEffectClass, int Level)
{
	if (!GetOwner() || !GetOwner()->HasAuthority() || !GameplayEffectClass)
	{
		return; // Only server can proceed, and the gameplay effect class must be valid
	}

	FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingSpec(GameplayEffectClass, Level, MakeEffectContext());
	ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
}

void UDkAbilitySystemComponent::OnHealthChanged(const FOnAttributeChangeData& ChangedData)
{
	if (ChangedData.NewValue <= 0 && DeathEffect)
	{
		ServerApplyGameplayEffectToSelf(DeathEffect);
	}
}
