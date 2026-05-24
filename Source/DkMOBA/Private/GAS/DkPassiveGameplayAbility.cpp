#include "GAS/DkPassiveGameplayAbility.h"
#include "GAS/DkAbilitySystemStatics.h"

UDkPassiveGameplayAbility::UDkPassiveGameplayAbility()
{
	// Safer to be handled server-side only rather than locally predicted on the client, 
	// since this ability is triggered by an event and doesn't have any player input directly tied to it.
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;

	// Passive ability can be activated even when the character is stunned
	ActivationBlockedTags.RemoveTag(UDkAbilitySystemStatics::GetStatusStunnedTag());
}

UDkPassiveGameplayAbility::UDkPassiveGameplayAbility(FGameplayTag TriggeringTag)
	: UDkPassiveGameplayAbility()
{
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	TriggerData.TriggerTag = TriggeringTag;
	AbilityTriggers.Add(TriggerData);
}