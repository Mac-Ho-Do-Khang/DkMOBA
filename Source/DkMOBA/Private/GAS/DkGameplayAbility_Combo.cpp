#include "GAS/DkGameplayAbility_Combo.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "GAS/DkAbilitySystemStatics.h"

UDkGameplayAbility_Combo::UDkGameplayAbility_Combo()
{
	AbilityTags.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
	BlockAbilitiesWithTag.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
}

void UDkGameplayAbility_Combo::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*	 ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*			 TriggerEventData)
{
	// Not enough resources to activate the ability, or failed to apply cooldowns, etc.
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ComboMontage)
		};

		PlayMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);

		PlayMontageTask->ReadyForActivation();
	}
}
