#include "GAS/DkGameplayAbility_Blackhole.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkTargetActor_BlackHole.h"
#include "GAS/DkTargetActor_GroundPick.h"

void UDkGameplayAbility_Blackhole::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		K2_EndAbility();
		return;
	}

	BlackHoleTargetMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this, NAME_None, BlackHoleTargetMontage
	);
	BlackHoleTargetMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
	BlackHoleTargetMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
	BlackHoleTargetMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
	BlackHoleTargetMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
	BlackHoleTargetMontageTask->ReadyForActivation();

	UAbilityTask_WaitTargetData* GroundPickWaitTargetDataTask{ UAbilityTask_WaitTargetData::WaitTargetData(
		this, NAME_None, EGameplayTargetingConfirmation::UserConfirmed, GroundPickTargetClass
	) };
	GroundPickWaitTargetDataTask->ValidData.AddDynamic(this, &UDkGameplayAbility_Blackhole::OnAbilityPlacementReceived);
	GroundPickWaitTargetDataTask->Cancelled.AddDynamic(this, &UDkGameplayAbility_Blackhole::OnAbilityPlacementCancelled);
	GroundPickWaitTargetDataTask->ReadyForActivation();

	AGameplayAbilityTargetActor* SpawnedTargetActor;
	GroundPickWaitTargetDataTask->BeginSpawningActor(this, GroundPickTargetClass, SpawnedTargetActor);
	ADkTargetActor_GroundPick* SpawnedGroundPickTargetActor{ Cast<ADkTargetActor_GroundPick>(SpawnedTargetActor) };
	if (SpawnedGroundPickTargetActor)
	{
		SpawnedGroundPickTargetActor->SetShouldDrawDebug(GetShouldDrawDebugTraces());
		SpawnedGroundPickTargetActor->SetTraceRadius(BlackHoleAreaRadius);
		SpawnedGroundPickTargetActor->SetTraceDistance(BlackHoleDistance);
	}
	GroundPickWaitTargetDataTask->FinishSpawningActor(this, SpawnedTargetActor);

	AddAimingEffect();
}

void UDkGameplayAbility_Blackhole::EndAbility(
	const FGameplayAbilitySpecHandle     Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool                                 bReplicateEndAbility,
	bool                                 bWasCancelled)
{
	RemoveAimingEffect();

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDkGameplayAbility_Blackhole::OnAbilityPlacementReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	RemoveAimingEffect();

	if (BlackHoleTargetMontageTask)
	{
		BlackHoleTargetMontageTask->OnBlendOut.RemoveAll(this);
		BlackHoleTargetMontageTask->OnCancelled.RemoveAll(this);
		BlackHoleTargetMontageTask->OnCompleted.RemoveAll(this);
		BlackHoleTargetMontageTask->OnInterrupted.RemoveAll(this);
	}

	if (HasAuthorityOrPredictionKey(CurrentActorInfo, &CurrentActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* HoldBlackHoleMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, BlackHoleTargetMontage)
		};
		HoldBlackHoleMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		HoldBlackHoleMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		HoldBlackHoleMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		HoldBlackHoleMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		HoldBlackHoleMontageTask->ReadyForActivation();
	}

	BlackHoleWaitTargetDataTask = UAbilityTask_WaitTargetData::WaitTargetData(
		this, NAME_None, EGameplayTargetingConfirmation::UserConfirmed, BlackHoleTargetClass
	);
	BlackHoleWaitTargetDataTask->ValidData.AddDynamic(this, &UDkGameplayAbility_Blackhole::OnBlackHoleTargetsReceived);
	BlackHoleWaitTargetDataTask->Cancelled.AddDynamic(this, &UDkGameplayAbility_Blackhole::OnBlackHoleTargetsReceived);
	BlackHoleWaitTargetDataTask->ReadyForActivation();

	AGameplayAbilityTargetActor* SpawnedTargetActor;
	BlackHoleWaitTargetDataTask->BeginSpawningActor(this, BlackHoleTargetClass, SpawnedTargetActor);
	ADkTargetActor_BlackHole* SpawnedBlackHoleTargetActor{ Cast<ADkTargetActor_BlackHole>(SpawnedTargetActor) };
	if (SpawnedBlackHoleTargetActor)
	{
		SpawnedBlackHoleTargetActor->ConfigureBlackHole(
			BlackHoleAreaRadius, BlackHolePullSpeed, BlackHoleDuration, GetAbilityOwnerTeamId()
		);
	}
	BlackHoleWaitTargetDataTask->FinishSpawningActor(this, SpawnedTargetActor);
	if (SpawnedBlackHoleTargetActor)
	{
		SpawnedBlackHoleTargetActor->SetActorLocation(
			UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 0).ImpactPoint
		);
	}
}

void UDkGameplayAbility_Blackhole::OnAbilityPlacementCancelled(const FGameplayAbilityTargetDataHandle& TargetData)
{
}

void UDkGameplayAbility_Blackhole::OnBlackHoleTargetsReceived(const FGameplayAbilityTargetDataHandle& TargetData)
{
}

void UDkGameplayAbility_Blackhole::AddAimingEffect()
{
	AimingGameplayEffectHandle = BP_ApplyGameplayEffectToOwner(AimingGameplayEffectClass);
}

void UDkGameplayAbility_Blackhole::RemoveAimingEffect()
{
	if (AimingGameplayEffectHandle.IsValid())
	{
		BP_RemoveGameplayEffectFromOwnerWithHandle(AimingGameplayEffectHandle);
	}
}
