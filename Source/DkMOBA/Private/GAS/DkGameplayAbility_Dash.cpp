#include "GAS/DkGameplayAbility_Dash.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/DkTargetActor_Around.h"

void UDkGameplayAbility_Dash::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!K2_CommitAbility() || !DashMontage)
	{
		K2_EndAbility();
		return;
	}

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayDashMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, DashMontage)
		};
		PlayDashMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Dash::K2_EndAbility);
		PlayDashMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Dash::K2_EndAbility);
		PlayDashMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Dash::K2_EndAbility);
		PlayDashMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Dash::K2_EndAbility);
		PlayDashMontageTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitDashStartEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetDashStartEventTag())
		};
		WaitDashStartEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Dash::OnDashStartEventReceived);
		WaitDashStartEventTask->ReadyForActivation();
	}
}

void UDkGameplayAbility_Dash::EndAbility(
	const FGameplayAbilitySpecHandle     Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool                                 bReplicateEndAbility,
	bool                                 bWasCancelled)
{
	UAbilitySystemComponent* OwnerAbilitySystemComponent{ GetAbilitySystemComponentFromActorInfo() };
	if (OwnerAbilitySystemComponent && DashMovementEffectHandle.IsValid())
	{
		OwnerAbilitySystemComponent->RemoveActiveGameplayEffect(DashMovementEffectHandle);
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(PushForwardTimerHandle);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

FGameplayTag UDkGameplayAbility_Dash::GetDashStartEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.Dash.Start");
}

void UDkGameplayAbility_Dash::PushForward()
{
	if (!OwnerCharacterMovementComponent)
	{
		return;
	}

	OwnerCharacterMovementComponent->AddInputVector(GetAvatarActorFromActorInfo()->GetActorForwardVector());

	if (UWorld* World = GetWorld())
	{
		PushForwardTimerHandle = World->GetTimerManager().SetTimerForNextTick(this, &UDkGameplayAbility_Dash::PushForward);
	}
}

void UDkGameplayAbility_Dash::OnDashStartEventReceived(FGameplayEventData Payload)
{
	if (K2_HasAuthority() && DashMovementEffectClass)
	{
		DashMovementEffectHandle = BP_ApplyGameplayEffectToOwner(DashMovementEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));
	}

	if (IsLocallyControlled())
	{
		if (ACharacter* OwningAvatarCharacter{ GetCachedAvatarCharacter() })
		{
			OwnerCharacterMovementComponent = OwningAvatarCharacter->GetCharacterMovement();
		}
		PushForward();
	}

	UAbilityTask_WaitTargetData* WaitDetectionTargetDataTask{
		UAbilityTask_WaitTargetData::WaitTargetData(this, NAME_None, EGameplayTargetingConfirmation::CustomMulti, DetectionTargetClass)
	};
	WaitDetectionTargetDataTask->ValidData.AddDynamic(this, &UDkGameplayAbility_Dash::OnDashTargetReceived);
	WaitDetectionTargetDataTask->ReadyForActivation();

	AGameplayAbilityTargetActor* SpawnedTargetActor;
	WaitDetectionTargetDataTask->BeginSpawningActor(this, DetectionTargetClass, SpawnedTargetActor);
	ADkTargetActor_Around* SpawnedDetectionTargetActor{ Cast<ADkTargetActor_Around>(SpawnedTargetActor) };
	if (SpawnedDetectionTargetActor)
	{
		SpawnedDetectionTargetActor->ConfigureDetection(DetectionRadius, GetAbilityOwnerTeamId());
	}
	WaitDetectionTargetDataTask->FinishSpawningActor(this, SpawnedTargetActor);
	if (SpawnedDetectionTargetActor)
	{
		SpawnedDetectionTargetActor->AttachToComponent(
			GetOwningComponentFromActorInfo(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, DetectionAttachmentSocketName
		);
	}
}

void UDkGameplayAbility_Dash::OnDashTargetReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (K2_HasAuthority())
	{
		BP_ApplyGameplayEffectToTarget(TargetDataHandle, DashHitEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));
		PushTargetsFromOwnerLocation(TargetDataHandle, DashHitPushSpeed);
	}
}
