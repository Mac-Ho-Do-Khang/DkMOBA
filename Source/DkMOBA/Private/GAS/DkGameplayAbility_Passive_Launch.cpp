#include "GAS/DkGameplayAbility_Passive_Launch.h"
#include "GAS/DkAbilitySystemStatics.h"

UDkGameplayAbility_Passive_Launch::UDkGameplayAbility_Passive_Launch()
	: UDkPassiveGameplayAbility(GetPassiveLaunchActivationTag())
{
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
