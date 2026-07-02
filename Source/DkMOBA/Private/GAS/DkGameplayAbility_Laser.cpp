#include "GAS/DkGameplayAbility_Laser.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitCancel.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "GAS/DkAbilityTask_ChannelResource.h"
#include "GAS/DkAttributeSet.h"
#include "GAS/DkTargetActor_Line.h"

void UDkGameplayAbility_Laser::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!K2_CommitAbility() || !LaserMontage)
	{
		K2_EndAbility();
		return;
	}

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayLaserMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, LaserMontage)
		};
		PlayLaserMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Laser::K2_EndAbility);
		PlayLaserMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Laser::K2_EndAbility);
		PlayLaserMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Laser::K2_EndAbility);
		PlayLaserMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Laser::K2_EndAbility);
		PlayLaserMontageTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitLaserShotEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetLaserShootEventTag())
		};
		WaitLaserShotEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Laser::OnLaserShootEventReceived);
		WaitLaserShotEventTask->ReadyForActivation();

		UAbilityTask_WaitCancel* WaitCancelTask{ UAbilityTask_WaitCancel::WaitCancel(this) };
		WaitCancelTask->OnCancel.AddDynamic(this, &UDkGameplayAbility_Laser::K2_EndAbility);
		WaitCancelTask->ReadyForActivation();
	}
}

FGameplayTag UDkGameplayAbility_Laser::GetLaserShootEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.Laser.Shoot");
}

void UDkGameplayAbility_Laser::OnLaserShootEventReceived(FGameplayEventData Payload)
{
	if (K2_HasAuthority())
	{
		UDkAbilityTask_ChannelResource* ChannelManaTask{
			UDkAbilityTask_ChannelResource::ChannelResource(this, ConsumptionEffectClass, UDkAttributeSet::GetManaAttribute())
		};
		ChannelManaTask->OnResourceDepleted.AddDynamic(this, &UDkGameplayAbility_Laser::K2_EndAbility);
		ChannelManaTask->ReadyForActivation();
	}

	UAbilityTask_WaitTargetData* WaitDamageTargetTask{
		UAbilityTask_WaitTargetData::WaitTargetData(this, NAME_None, EGameplayTargetingConfirmation::CustomMulti, LineTargetActorClass)
	};
	WaitDamageTargetTask->ValidData.AddDynamic(this, &UDkGameplayAbility_Laser::OnTargetReceived);
	WaitDamageTargetTask->ReadyForActivation();

	AGameplayAbilityTargetActor* SpawnedTargetActor;
	WaitDamageTargetTask->BeginSpawningActor(this, LineTargetActorClass, SpawnedTargetActor);

	ADkTargetActor_Line* LineTargetActor{ Cast<ADkTargetActor_Line>(SpawnedTargetActor) };
	if (LineTargetActor)
	{
		LineTargetActor->ConfigureTargetSettings(
			LineTargetActorRange, 
			LineTargetActorRadius, 
			LineTargetActorTargetingInterval, 
			GetAbilityOwnerTeamId(),
			GetShouldDrawDebugTraces()
		);
	}
	WaitDamageTargetTask->FinishSpawningActor(this, SpawnedTargetActor);
	if (LineTargetActor)
	{
		LineTargetActor->AttachToComponent(
			GetOwningComponentFromActorInfo(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, LineTargetActorAttachmentSocketName
		);
	}
}

void UDkGameplayAbility_Laser::OnTargetReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (K2_HasAuthority())
	{
		BP_ApplyGameplayEffectToTarget(TargetDataHandle, HitEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));
	}
	PushTargets(TargetDataHandle, GetAvatarActorFromActorInfo()->GetActorForwardVector() * HitEffectPushSpeed);
}
