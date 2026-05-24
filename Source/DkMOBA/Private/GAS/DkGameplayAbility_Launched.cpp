#include "GAS/DkGameplayAbility_Launched.h"
#include "GAS/DkAbilitySystemStatics.h"

UDkGameplayAbility_Launched::UDkGameplayAbility_Launched()
	: UDkPassiveGameplayAbility(GetPassiveLaunchActivationTag())
{
}

void UDkGameplayAbility_Launched::ActivateAbility(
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

FGameplayTag UDkGameplayAbility_Launched::GetPassiveLaunchActivationTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.Passive.Launch.Activate");
}
