#include "GAS/DkPlayerAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

void UDkPlayerAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Replicate the defined attribute to clients, using the OnRep_<Attribute> function to handle updates
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, Intelligence,			COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, Strength,				COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, Experience,			COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, PrevLevelExperience,	COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, NextLevelExperience,	COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, Level,				COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, UpgradePoints,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, MaxLevel,				COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, MaxLevelExperience,	COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkPlayerAttributeSet, Gold,					COND_None, REPNOTIFY_Always);
}

void UDkPlayerAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	if (Attribute == GetExperienceAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
	else if (Attribute == GetLevelAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 1.f, GetMaxLevel());
	}
	else if (Attribute == GetGoldAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
}

void UDkPlayerAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetExperienceAttribute())
	{
		SetExperience(FMath::Max(GetExperience(), 0.f));
	}
	else if (Data.EvaluatedData.Attribute == GetLevelAttribute())
	{
		SetLevel(FMath::Clamp(GetLevel(), 1.f, GetMaxLevel()));
	}
	else if (Data.EvaluatedData.Attribute == GetGoldAttribute())
	{
		SetGold(FMath::Max(GetGold(), 0.f));
	}
}

void UDkPlayerAttributeSet::OnRep_Intelligence(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, Intelligence, OldValue);
}

void UDkPlayerAttributeSet::OnRep_Strength(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, Strength, OldValue);
}

void UDkPlayerAttributeSet::OnRep_Experience(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, Experience, OldValue);
}

void UDkPlayerAttributeSet::OnRep_PrevLevelExperience(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, PrevLevelExperience, OldValue);
}

void UDkPlayerAttributeSet::OnRep_NextLevelExperience(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, NextLevelExperience, OldValue);
}

void UDkPlayerAttributeSet::OnRep_Level(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, Level, OldValue);
}

void UDkPlayerAttributeSet::OnRep_UpgradePoints(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, UpgradePoints, OldValue);
}

void UDkPlayerAttributeSet::OnRep_MaxLevel(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, MaxLevel, OldValue);
}

void UDkPlayerAttributeSet::OnRep_MaxLevelExperience(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, MaxLevelExperience, OldValue);
}

void UDkPlayerAttributeSet::OnRep_Gold(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkPlayerAttributeSet, Gold, OldValue);
}