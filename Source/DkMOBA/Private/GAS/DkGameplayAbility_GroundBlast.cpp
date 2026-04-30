#include "GAS/DkGameplayAbility_GroundBlast.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkTargetActor_GroundPick.h"

UDkGameplayAbility_GroundBlast::UDkGameplayAbility_GroundBlast()
{
	ActivationOwnedTags.AddTag(UDkAbilitySystemStatics::GetStatusAimingTag());
	BlockAbilitiesWithTag.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
}

void UDkGameplayAbility_GroundBlast::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*	 ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*			 TriggerEventData)
{
	if (!HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		return;
	}

	UAbilityTask_PlayMontageAndWait* PlayGroundBlastMontageTask{
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, BlastTargetMontage)
	};
	PlayGroundBlastMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_GroundBlast::K2_EndAbility);
	PlayGroundBlastMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_GroundBlast::K2_EndAbility);
	PlayGroundBlastMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_GroundBlast::K2_EndAbility);
	PlayGroundBlastMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_GroundBlast::K2_EndAbility);
	PlayGroundBlastMontageTask->ReadyForActivation();

	UAbilityTask_WaitTargetData* WaitForGroundPickTargetDataTask{
		UAbilityTask_WaitTargetData::WaitTargetData(this, NAME_None, EGameplayTargetingConfirmation::UserConfirmed, GroundPickTargetClass)
	};
	WaitForGroundPickTargetDataTask->ValidData.AddDynamic(this, &UDkGameplayAbility_GroundBlast::OnTargetPickConfirmed);
	WaitForGroundPickTargetDataTask->Cancelled.AddDynamic(this, &UDkGameplayAbility_GroundBlast::OnTargetPickCancelled);
	WaitForGroundPickTargetDataTask->ReadyForActivation();

	
	AGameplayAbilityTargetActor* SpawnedTargetActor;
	WaitForGroundPickTargetDataTask->BeginSpawningActor(this, GroundPickTargetClass, SpawnedTargetActor);
	ADkTargetActor_GroundPick* SpawnedGroundPickTargetActor{ Cast<ADkTargetActor_GroundPick>(SpawnedTargetActor) };
	if (SpawnedGroundPickTargetActor)
	{
		SpawnedGroundPickTargetActor->SetShouldDrawDebug(GetShouldDrawDebugTraces());
		SpawnedGroundPickTargetActor->SetTraceRadius(BlastAreaRadius);
		SpawnedGroundPickTargetActor->SetTraceDistance(BlastDistance);
	}
	WaitForGroundPickTargetDataTask->FinishSpawningActor(this, SpawnedTargetActor);
}

void UDkGameplayAbility_GroundBlast::OnTargetPickConfirmed(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if(!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	if (K2_HasAuthority())
	{
		BP_ApplyGameplayEffectToTarget(
			TargetDataHandle, 
			BlastDamageEffectDef.DamageEffectClass, 
			GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo)
		);
		PushTargets(TargetDataHandle, BlastDamageEffectDef.PushVelocity);
	}

	FGameplayCueParameters BlastGameplayCueParameters;
	BlastGameplayCueParameters.Location = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 1).ImpactPoint;
	BlastGameplayCueParameters.RawMagnitude = BlastAreaRadius;

	// Trigger the blast and camera shake gameplay cues
	GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(
		BlastGameplayCueTag, BlastGameplayCueParameters
	);
	GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(
		UDkAbilitySystemStatics::GetCameraShakeGameplayCueTag(), FGameplayCueParameters{}
	);

	UAnimInstance* OwnerAnimInstance{ GetOwnerAnimInstance() };
	if (OwnerAnimInstance && BlastCastMontage)
	{
		OwnerAnimInstance->Montage_Play(BlastCastMontage);
	}

	K2_EndAbility();
}

void UDkGameplayAbility_GroundBlast::OnTargetPickCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	K2_EndAbility();
}
