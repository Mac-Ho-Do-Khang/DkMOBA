#include "GAS/DkAttributeSet.h"
#include "Net/UnrealNetwork.h"

void UDkAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	// Replicate the defined attribute to clients, using the OnRep_<Attribute> function to handle updates
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, Health,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, MaxHealth,	COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, Mana,		COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UDkAttributeSet, MaxMana,	COND_None, REPNOTIFY_Always);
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
