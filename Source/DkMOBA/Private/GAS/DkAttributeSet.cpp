#include "GAS/DkAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

void UDkAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Replicate the defined attribute to clients, using the OnRep_<Attribute> function to handle updates
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, Health,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, MaxHealth,	COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, Mana,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, MaxMana,	COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, Damage,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, Armor,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, MoveSpeed,	COND_None, REPNOTIFY_Always);
}

void UDkAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
}

void UDkAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
		SetCachedHealthPercent(GetMaxHealth() > 0.f ? GetHealth() / GetMaxHealth() : 0.f);
	}
	else if (Data.EvaluatedData.Attribute == GetManaAttribute())
	{
		SetMana(FMath::Clamp(GetMana(), 0.f, GetMaxMana()));
		SetCachedManaPercent(GetMaxMana() > 0.f ? GetMana() / GetMaxMana() : 0.f);
	}
}

void UDkAttributeSet::RescaleHealthOnMaxHealthChanged()
{
	if (!GetOwningActor() || !GetOwningActor()->HasAuthority())
	{
		return;
	}

	if (GetCachedHealthPercent() != 0.f && GetHealth() != 0.f)
	{
		SetHealth(GetMaxHealth() * GetCachedHealthPercent());
	}
}

void UDkAttributeSet::RescaleManaOnMaxManaChanged()
{
	if (!GetOwningActor() || !GetOwningActor()->HasAuthority())
	{
		return;
	}

	if (GetCachedManaPercent() != 0.f && GetMana() != 0.f)
	{
		SetMana(GetMaxMana() * GetCachedManaPercent());
	}
}

void UDkAttributeSet::OnRep_Health(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, Health, OldValue);
}

void UDkAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, MaxHealth, OldValue);
}

void UDkAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, Mana, OldValue);
}

void UDkAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, MaxMana, OldValue);
}

void UDkAttributeSet::OnRep_Damage(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, Damage, OldValue);
}

void UDkAttributeSet::OnRep_Armor(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, Armor, OldValue);
}

void UDkAttributeSet::OnRep_MoveSpeed(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UDkAttributeSet, MoveSpeed, OldValue);
}
