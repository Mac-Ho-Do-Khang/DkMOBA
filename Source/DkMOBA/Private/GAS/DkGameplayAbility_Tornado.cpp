#include "GAS/DkGameplayAbility_Tornado.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitCancel.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

void UDkGameplayAbility_Tornado::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayTornadoMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, TornadoMontage)
		};
		PlayTornadoMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Tornado::K2_EndAbility);
		PlayTornadoMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Tornado::K2_EndAbility);
		PlayTornadoMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Tornado::K2_EndAbility);
		PlayTornadoMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Tornado::K2_EndAbility);
		PlayTornadoMontageTask->ReadyForActivation();

		if (K2_HasAuthority())
		{
			UAbilityTask_WaitGameplayEvent* WaitTornadoDamageEventTask{
				UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetTornadoDamageEventTag(), nullptr, false)
			};
			WaitTornadoDamageEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Tornado::OnTornadoDamageEventReceived);
			WaitTornadoDamageEventTask->ReadyForActivation();
		}

		UAbilityTask_WaitCancel* WaitCancelTask{ UAbilityTask_WaitCancel::WaitCancel(this) };
		WaitCancelTask->OnCancel.AddDynamic(this, &UDkGameplayAbility_Tornado::K2_EndAbility);
		WaitCancelTask->ReadyForActivation();

		UAbilityTask_WaitDelay* WaitTornadoDurationTask{ UAbilityTask_WaitDelay::WaitDelay(this, TornadoDuration) };
		WaitTornadoDurationTask->OnFinish.AddDynamic(this, &UDkGameplayAbility_Tornado::K2_EndAbility);
		WaitTornadoDurationTask->ReadyForActivation();
	}
}

FGameplayTag UDkGameplayAbility_Tornado::GetTornadoDamageEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.Tornado.Damage");
}

void UDkGameplayAbility_Tornado::OnTornadoDamageEventReceived(FGameplayEventData Payload)
{
	if (K2_HasAuthority())
	{
		BP_ApplyGameplayEffectToTarget(Payload.TargetData, TornadoHitEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));
		PushTargetsFromOwnerLocation(Payload.TargetData, TornadoHitPushSpeed);
	}
}
