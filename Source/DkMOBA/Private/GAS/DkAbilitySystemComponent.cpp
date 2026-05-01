#include "GAS/DkAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayEffectExtension.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkAttributeSet.h"
#include "GAS/DkPlayerAttributeSet.h"
#include "GAS/DkPrimaryDA_AbilitySystemGenerics.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "GameplayEffectTypes.h"

UDkAbilitySystemComponent::UDkAbilitySystemComponent()
{
	GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetHealthAttribute())
		.AddUObject(this, &UDkAbilitySystemComponent::OnHealthChanged);
	GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
		.AddUObject(this, &UDkAbilitySystemComponent::OnManaChanged);
	GetGameplayAttributeValueChangeDelegate(UDkPlayerAttributeSet::GetExperienceAttribute())
		.AddUObject(this, &UDkAbilitySystemComponent::OnPlayerExperienceChanged);

	GenericConfirmInputID = (int32)EDkAbilityInputID::Confirm;
	GenericCancelInputID = (int32)EDkAbilityInputID::Cancel;
}

void UDkAbilitySystemComponent::ApplyInitialEffects()
{
	if (!AbilitySystemGenericsData)
	{
		return;
	}

	for (const TSubclassOf<UGameplayEffect>& Effect : AbilitySystemGenericsData->GetInitialEffects())
	{
		if (Effect)
		{
			ServerApplyGameplayEffectToSelf(Effect);
		}
	}
}

void UDkAbilitySystemComponent::ApplyFullStatusEffects()
{
	if (!AbilitySystemGenericsData)
	{
		return;
	}

	ServerApplyGameplayEffectToSelf(AbilitySystemGenericsData->GetFullStatusEffect());
}

void UDkAbilitySystemComponent::GrantInitialAbilities()
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	if (!AbilitySystemGenericsData)
	{
		return;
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

	for (const TSubclassOf<UGameplayAbility>& PassiveAbility : AbilitySystemGenericsData->GetPassiveAbilities())
	{
		if (PassiveAbility)
		{
			GiveAbility(FGameplayAbilitySpec(PassiveAbility, 1 /* already learned */, INDEX_NONE, nullptr));
		}
	}
}

void UDkAbilitySystemComponent::InitializeBaseAttributes()
{
	if (!AbilitySystemGenericsData || !AbilitySystemGenericsData->GetBaseStatsDataTable() || !GetOwner())
	{
		return;
	}

	FDkPlayerBaseStats* BaseStats{};
	const UDataTable* BaseStatsDataTable{ AbilitySystemGenericsData->GetBaseStatsDataTable() };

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

	const FRealCurve* ExperienceCurve{ AbilitySystemGenericsData->GetExperienceCurve() };
	if (ExperienceCurve)
	{
		int MaxLevel{ ExperienceCurve->GetNumKeys() };
		SetNumericAttributeBase(UDkPlayerAttributeSet::GetMaxLevelAttribute(), MaxLevel);

		float MaxLevelExperience{ ExperienceCurve->GetKeyValue(ExperienceCurve->GetLastKeyHandle()) };
		SetNumericAttributeBase(UDkPlayerAttributeSet::GetMaxLevelExperienceAttribute(), MaxLevelExperience);

		UE_LOG(LogTemp, Warning, TEXT("Initialized base attributes for %s. MaxLevel: %d, MaxLevelExperience: %f"), *GetOwner()->GetName(), MaxLevel, MaxLevelExperience);
	}

	OnPlayerExperienceChanged(FOnAttributeChangeData{}); // Initialize experience (and thus level) to 0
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

bool UDkAbilitySystemComponent::IsAtMaxLevel() const
{
	bool bLevelAttributeFound{ false };
	float CurrentLevel{ GetGameplayAttributeValue(UDkPlayerAttributeSet::GetLevelAttribute(), bLevelAttributeFound) };
	float MaxLevel{ GetGameplayAttributeValue(UDkPlayerAttributeSet::GetMaxLevelAttribute(), bLevelAttributeFound) };
	return CurrentLevel >= MaxLevel;
}

void UDkAbilitySystemComponent::ServerUpgradeAbilityWithInputID_Implementation(EDkAbilityInputID AbilityInputID)
{
	bool bUpgradePointsFound{};

	float UpgradePoints{ GetGameplayAttributeValue(UDkPlayerAttributeSet::GetUpgradePointsAttribute(), bUpgradePointsFound) };
	if (!bUpgradePointsFound || UpgradePoints <= 0)
	{
		return;
	}

	FGameplayAbilitySpec* AbilitySpec{ FindAbilitySpecFromInputID((int32)AbilityInputID) };
	if (!AbilitySpec || !AbilitySpec->Ability || UDkAbilitySystemStatics::IsAbilityAtMaxLevel(*AbilitySpec))
	{
		return;
	}

	SetNumericAttributeBase(UDkPlayerAttributeSet::GetUpgradePointsAttribute(), UpgradePoints - 1); // Spend 1 upgrade point
	AbilitySpec->Level += 1; // Upgrade the ability by increasing its level by 1

	// Mark the ability spec as dirty to ensure the changes are replicated to clients
	MarkAbilitySpecDirty(*AbilitySpec);
	// Notify the owning client about the ability level upgrade so it can update any relevant UI or logic
	ClientAbilitySpecLevelUpgraded(AbilitySpec->Handle, AbilitySpec->Level);
}

bool UDkAbilitySystemComponent::ServerUpgradeAbilityWithInputID_Validate(EDkAbilityInputID AbilityInputID)
{
	return true; // No specific validation logic needed for this function
}

void UDkAbilitySystemComponent::ClientAbilitySpecLevelUpgraded_Implementation(FGameplayAbilitySpecHandle UpdatedAbilitySpecHandle, int NewLevel)
{
	FGameplayAbilitySpec* AbilitySpec{ FindAbilitySpecFromHandle(UpdatedAbilitySpecHandle) };
	if (AbilitySpec)
	{
		AbilitySpec->Level = NewLevel;

		// Broadcast the ability spec dirty event to update any relevant UI or logic on the client
		AbilitySpecDirtiedCallbacks.Broadcast(*AbilitySpec);
	}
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

			if (AbilitySystemGenericsData && AbilitySystemGenericsData->GetDeathEffect())
			{
				// Dead status tag is applied in the death gameplay effect, so we don't need to add it here
				ServerApplyGameplayEffectToSelf(AbilitySystemGenericsData->GetDeathEffect());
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

void UDkAbilitySystemComponent::OnPlayerExperienceChanged(const FOnAttributeChangeData& ChangedData)
{
	if (!GetOwner() || !GetOwner()->HasAuthority())
	{
		return; // Only server can proceed
	}

	if (!AbilitySystemGenericsData)
	{
		return;
	}

	float CurrentExperience{ ChangedData.NewValue };
	const FRealCurve* ExperienceCurve{ AbilitySystemGenericsData->GetExperienceCurve() };
	if (!ExperienceCurve)
	{
		return;
	}

	float PreviousLevelExpperience{}, NextLevelExperience{}, NewLevel{ 1 };
	for (TIndexedContainerIterator Iter { ExperienceCurve->GetKeyHandleIterator() }; Iter; ++Iter)
	{
		float ExperienceToReachLevel{ ExperienceCurve->GetKeyValue(*Iter) };
		if (CurrentExperience < ExperienceToReachLevel)
		{
			NextLevelExperience = ExperienceToReachLevel;
		}
		else
		{
			NewLevel = Iter.GetIndex() + 1;
			PreviousLevelExpperience = ExperienceToReachLevel;
		}
	}

	float CurrentLevel{ GetNumericAttributeBase(UDkPlayerAttributeSet::GetLevelAttribute()) };
	float CurrentUpgradePoints{ GetNumericAttributeBase(UDkPlayerAttributeSet::GetUpgradePointsAttribute()) };
	float LevelsGained{ NewLevel - CurrentLevel };
	float NewUpgradePoints{ CurrentUpgradePoints + LevelsGained }; // 1 upgrade point per level gained

	SetNumericAttributeBase(UDkPlayerAttributeSet::GetLevelAttribute(), NewLevel);
	SetNumericAttributeBase(UDkPlayerAttributeSet::GetPrevLevelExperienceAttribute(), PreviousLevelExpperience);
	SetNumericAttributeBase(UDkPlayerAttributeSet::GetNextLevelExperienceAttribute(), NextLevelExperience);
	SetNumericAttributeBase(UDkPlayerAttributeSet::GetUpgradePointsAttribute(), NewUpgradePoints);
}
