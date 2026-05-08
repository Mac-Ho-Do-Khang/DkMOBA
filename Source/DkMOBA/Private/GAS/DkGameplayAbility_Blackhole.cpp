#include "GAS/DkGameplayAbility_Blackhole.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkTargetActor_BlackHole.h"
#include "GAS/DkTargetActor_GroundPick.h"

UDkGameplayAbility_Blackhole::UDkGameplayAbility_Blackhole()
{
	ActivationOwnedTags.AddTag(UDkAbilitySystemStatics::GetStatusAimingTag());
	BlockAbilitiesWithTag.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
}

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
	RemoveFocusingEffect();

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
	AddFocusingEffect();

	if (BlackHoleTargetMontageTask)
	{
		BlackHoleTargetMontageTask->OnBlendOut.RemoveAll(this);
		BlackHoleTargetMontageTask->OnCancelled.RemoveAll(this);
		BlackHoleTargetMontageTask->OnCompleted.RemoveAll(this);
		BlackHoleTargetMontageTask->OnInterrupted.RemoveAll(this);
	}

	if (HasAuthorityOrPredictionKey(CurrentActorInfo, &CurrentActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* BlackHoleHoldMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, BlackHoleHoldMontage)
		};
		BlackHoleHoldMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleHoldMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleHoldMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleHoldMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleHoldMontageTask->ReadyForActivation();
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
			UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 1).ImpactPoint
		);

		if (GetShouldDrawDebugTraces())
		{
			DrawDebugSphere(GetWorld(), SpawnedBlackHoleTargetActor->GetActorLocation(), BlackHoleAreaRadius, 32, FColor::Purple, false, BlackHoleDuration);
		}
	}
}

void UDkGameplayAbility_Blackhole::OnAbilityPlacementCancelled(const FGameplayAbilityTargetDataHandle& TargetData)
{
	K2_EndAbility();
}

void UDkGameplayAbility_Blackhole::OnBlackHoleTargetsReceived(const FGameplayAbilityTargetDataHandle& TargetData)
{
	FHitResult BlowUpCenterHitResult{ UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetData, 1) };
	FVector BlowUpCenterLocation{ BlowUpCenterHitResult.ImpactPoint };

	if (K2_HasAuthority())
	{
		// Apply damage to targets
		BP_ApplyGameplayEffectToTarget(TargetData, BlackHoleDamageEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));
		
		// Push targets away from the center of the black hole
		PushTargetsFromLocation(TargetData, BlowUpCenterLocation, BlackHolePushSpeed);

		// Play explosion montage
		UAbilityTask_PlayMontageAndWait* BlackHoleExplodeMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, BlackHoleExplodeMontage)
		};
		BlackHoleExplodeMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleExplodeMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleExplodeMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleExplodeMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Blackhole::K2_EndAbility);
		BlackHoleExplodeMontageTask->ReadyForActivation();
	}
	else
	{
		PlayMontageLocally(BlackHoleExplodeMontage);
	}

	// Trigger explosion gameplay cue
	FGameplayCueParameters BlackHoleExplosionCueParameters;
	BlackHoleExplosionCueParameters.Location = BlowUpCenterLocation;
	BlackHoleExplosionCueParameters.RawMagnitude = BlackHoleAreaRadius;
	GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(BlackHoleExplosionGameplayCueTag, BlackHoleExplosionCueParameters);
	GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(
		UDkAbilitySystemStatics::GetCameraShakeGameplayCueTag(), BlackHoleExplosionCueParameters
	);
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

void UDkGameplayAbility_Blackhole::AddFocusingEffect()
{
	FocusingGameplayEffectHandle = BP_ApplyGameplayEffectToOwner(FocusingGameplayEffectClass);
}

void UDkGameplayAbility_Blackhole::RemoveFocusingEffect()
{
	if (FocusingGameplayEffectHandle.IsValid())
	{
		BP_RemoveGameplayEffectFromOwnerWithHandle(FocusingGameplayEffectHandle);
	}
}
