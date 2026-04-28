#include "GAS/DkGameplayAbility_UpperCut.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

void UDkGameplayAbility_UpperCut::ActivateAbility(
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

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayUpperCutMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, UpperCutMontage) 
		};
		PlayUpperCutMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitUpperCutLaunchEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetUpperCutLaunchTag())
		};
		WaitUpperCutLaunchEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_UpperCut::LaunchUpperCut);
		WaitUpperCutLaunchEventTask->ReadyForActivation();
	}
}

FGameplayTag UDkGameplayAbility_UpperCut::GetUpperCutLaunchTag()
{
	return FGameplayTag::RequestGameplayTag(FName("Ability.UpperCut.Launch"));
}

void UDkGameplayAbility_UpperCut::LaunchUpperCut(FGameplayEventData EventData)
{
	if (!K2_HasAuthority())
	{
		return;
	}

	TArray<FHitResult> HitResults{ GetHitResultsFromAttackTargetLocationsData(
		EventData.TargetData, SphereTraceRadius, ETeamAttitude::Hostile, GetShouldDrawDebugTraces()
	) };

	// Push self upwards
	PushTarget(GetAvatarActorFromActorInfo(), FVector::UpVector *UpperCutSelfLaunchSpeed);

	// Push hit targets upwards
	for (const FHitResult& HitResult : HitResults)
	{
		PushTarget(HitResult.GetActor(), FVector::UpVector * UpperCutTargetLaunchSpeed);
	}
}
