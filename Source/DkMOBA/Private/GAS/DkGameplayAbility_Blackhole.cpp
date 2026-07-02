#include "GAS/DkGameplayAbility_Blackhole.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkTargetActor_BlackHole.h"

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

	StartGroundPickTargeting(GroundPickTargetClass, BlackHoleAreaRadius, BlackHoleDistance, BlackHoleTargetMontage);

	AddAimingEffect();
}

void UDkGameplayAbility_Blackhole::OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	RemoveAimingEffect();
	AddFocusingEffect();

	UnbindGroundTargetMontageEndDelegates();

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
