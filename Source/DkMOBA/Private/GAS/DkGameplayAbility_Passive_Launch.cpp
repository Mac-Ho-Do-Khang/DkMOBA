#include "GAS/DkGameplayAbility_Passive_Launch.h"

UDkGameplayAbility_Passive_Launch::UDkGameplayAbility_Passive_Launch()
{
	// Safer to be handled server-side only rather than locally predicted on the client, 
	// since this ability is triggered by an event and doesn't have any player input directly tied to it.
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;

	FAbilityTriggerData TriggerData;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	TriggerData.TriggerTag = GetPassiveLaunchActivationTag();
	AbilityTriggers.Add(TriggerData);
}

void UDkGameplayAbility_Passive_Launch::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle, 
	const FGameplayAbilityActorInfo*	 ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData*			 TriggerEventData)
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	if (K2_HasAuthority())
	{
		PushSelf(TriggerEventData->TargetData.Get(0)->GetHitResult()->ImpactNormal);
		K2_EndAbility();
	}
}

FGameplayTag UDkGameplayAbility_Passive_Launch::GetPassiveLaunchActivationTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.Passive.Launch.Activate");
}
