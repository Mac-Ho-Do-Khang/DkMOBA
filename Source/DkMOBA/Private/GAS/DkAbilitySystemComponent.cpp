#include "GAS/DkAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkAttributeSet.h"
#include "GAS/DkPlayerAttributeSet.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "GameplayEffectTypes.h"

UDkAbilitySystemComponent::UDkAbilitySystemComponent()
{
	GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetHealthAttribute())
		.AddUObject(this, &UDkAbilitySystemComponent::OnHealthChanged);
	GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
		.AddUObject(this, &UDkAbilitySystemComponent::OnManaChanged);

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

	for (const TSubclassOf<UGameplayAbility>& PassiveAbility : PassiveAbilities)
	{
		if (PassiveAbility)
		{
			GiveAbility(FGameplayAbilitySpec(PassiveAbility, 1 /* already learned */, INDEX_NONE, nullptr));
		}
	}
}

void UDkAbilitySystemComponent::InitializeBaseAttributes()
{
	if (!BaseStatsDataTable || !GetOwner())
	{
		return;
	}

	FDkPlayerBaseStats* BaseStats{};

	for (const TPair<FName, uint8*>& BaseStatRow : BaseStatsDataTable->GetRowMap())
	{
		BaseStats = BaseStatsDataTable->FindRow<FDkPlayerBaseStats>(BaseStatRow.Key, "");
		if (BaseStats && BaseStats->CharacterClass == GetOwner()->GetClass())
		{
			break;
		}
	}

	if (BaseStats)
	{
		SetNumericAttributeBase(UDkAttributeSet::GetMaxHealthAttribute(), BaseStats->BaseMaxHealth);
		SetNumericAttributeBase(UDkAttributeSet::GetMaxManaAttribute(), BaseStats->BaseMaxMana);
		SetNumericAttributeBase(UDkAttributeSet::GetDamageAttribute(), BaseStats->BaseDamage);
		SetNumericAttributeBase(UDkAttributeSet::GetArmorAttribute(), BaseStats->BaseArmor);
		SetNumericAttributeBase(UDkAttributeSet::GetMoveSpeedAttribute(), BaseStats->BaseMoveSpeed);

		SetNumericAttributeBase(UDkPlayerAttributeSet::GetStrengthAttribute(), BaseStats->Strength);
		SetNumericAttributeBase(UDkPlayerAttributeSet::GetStrengthGrowthRateAttribute(), BaseStats->StrengthGrowthRate);
		SetNumericAttributeBase(UDkPlayerAttributeSet::GetIntelligenceAttribute(), BaseStats->Intelligence);
		SetNumericAttributeBase(UDkPlayerAttributeSet::GetIntelligenceGrowthRateAttribute(), BaseStats->IntelligenceGrowthRate);
	}
}

void UDkAbilitySystemComponent::ServerInitASC()
{
	/// @note The order of these function calls shall be as is, to ensure that the character's attributes are properly
	/// initialized before applying any effects or granting any abilities that may depend on those attributes.
	InitializeBaseAttributes();
	ApplyInitialEffects();
	GrantInitialAbilities();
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
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	bool bHealthAttributeFound{ false };
	float MaxHealth{ GetGameplayAttributeValue(UDkAttributeSet::GetMaxHealthAttribute(), bHealthAttributeFound) };

	if (bHealthAttributeFound && ChangedData.NewValue >= MaxHealth)
	{
		if (!HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusHealthFullTag()))
		{
			// Done locally only
			AddLooseGameplayTag(UDkAbilitySystemStatics::GetStatusHealthFullTag());
		}
	}
	else
	{
		RemoveLooseGameplayTag(UDkAbilitySystemStatics::GetStatusHealthFullTag());
	}

	if (ChangedData.NewValue <= 0)
	{
		if (!HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusHealthEmptyTag()))
		{
			AddLooseGameplayTag(UDkAbilitySystemStatics::GetStatusHealthEmptyTag());

			if (DeathEffect)
			{
				// Dead status tag is applied in the death gameplay effect, so we don't need to add it here
				ServerApplyGameplayEffectToSelf(DeathEffect);
			}

			FGameplayEventData DeathEventData; // Carries information such as source of damage (killer)
			if (ChangedData.GEModData)
			{
				DeathEventData.ContextHandle = ChangedData.GEModData->EffectSpec.GetContext();
			}
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
				GetOwner(), UDkAbilitySystemStatics::GetStatusDeadTag(), DeathEventData
			);
		}
	}
	else
	{
		RemoveLooseGameplayTag(UDkAbilitySystemStatics::GetStatusHealthEmptyTag());
	}
}

void UDkAbilitySystemComponent::OnManaChanged(const FOnAttributeChangeData& ChangedData)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	bool bManaAttributeFound{ false };
	float MaxMana{ GetGameplayAttributeValue(UDkAttributeSet::GetMaxManaAttribute(), bManaAttributeFound) };

	if (bManaAttributeFound && ChangedData.NewValue >= MaxMana)
	{
		if (!HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusManaFullTag()))
		{
			AddLooseGameplayTag(UDkAbilitySystemStatics::GetStatusManaFullTag());
		}
	}
	else
	{
		RemoveLooseGameplayTag(UDkAbilitySystemStatics::GetStatusManaFullTag());
	}

	if (ChangedData.NewValue <= 0)
	{
		if (!HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusManaEmptyTag()))
		{
			AddLooseGameplayTag(UDkAbilitySystemStatics::GetStatusManaEmptyTag());
		}
	}
	else
	{
		RemoveLooseGameplayTag(UDkAbilitySystemStatics::GetStatusManaEmptyTag());
	}
}
