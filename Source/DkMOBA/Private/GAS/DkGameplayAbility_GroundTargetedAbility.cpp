#include "GAS/DkGameplayAbility_GroundTargetedAbility.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkTargetActor_GroundPick.h"

UDkGameplayAbility_GroundTargetedAbility::UDkGameplayAbility_GroundTargetedAbility()
{
	ActivationOwnedTags.AddTag(UDkAbilitySystemStatics::GetStatusAimingTag());
	BlockAbilitiesWithTag.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
}

void UDkGameplayAbility_GroundTargetedAbility::EndAbility(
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

void UDkGameplayAbility_GroundTargetedAbility::StartGroundPickTargeting(
	TSubclassOf<ADkTargetActor_GroundPick> GroundPickTargetClass,
	float                                  TraceRadius,
	float                                  TraceDistance,
	UAnimMontage*                          TargetMontage)
{
	if (TargetMontage)
	{
		GroundTargetMontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, TargetMontage);
		GroundTargetMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_GroundTargetedAbility::K2_EndAbility);
		GroundTargetMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_GroundTargetedAbility::K2_EndAbility);
		GroundTargetMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_GroundTargetedAbility::K2_EndAbility);
		GroundTargetMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_GroundTargetedAbility::K2_EndAbility);
		GroundTargetMontageTask->ReadyForActivation();
	}

	UAbilityTask_WaitTargetData* GroundPickWaitTargetDataTask{ UAbilityTask_WaitTargetData::WaitTargetData(
		this, NAME_None, EGameplayTargetingConfirmation::UserConfirmed, GroundPickTargetClass
	) };
	GroundPickWaitTargetDataTask->ValidData.AddDynamic(this, &UDkGameplayAbility_GroundTargetedAbility::HandleGroundTargetDataValid);
	GroundPickWaitTargetDataTask->Cancelled.AddDynamic(this, &UDkGameplayAbility_GroundTargetedAbility::HandleGroundTargetDataCancelled);
	GroundPickWaitTargetDataTask->ReadyForActivation();

	AGameplayAbilityTargetActor* SpawnedTargetActor;
	GroundPickWaitTargetDataTask->BeginSpawningActor(this, GroundPickTargetClass, SpawnedTargetActor);
	ADkTargetActor_GroundPick* SpawnedGroundPickTargetActor{ Cast<ADkTargetActor_GroundPick>(SpawnedTargetActor) };
	if (SpawnedGroundPickTargetActor)
	{
		SpawnedGroundPickTargetActor->SetShouldDrawDebug(GetShouldDrawDebugTraces());
		SpawnedGroundPickTargetActor->SetTraceRadius(TraceRadius);
		SpawnedGroundPickTargetActor->SetTraceDistance(TraceDistance);
		ConfigureGroundPickTargetActor(SpawnedGroundPickTargetActor);
	}
	GroundPickWaitTargetDataTask->FinishSpawningActor(this, SpawnedTargetActor);
}

void UDkGameplayAbility_GroundTargetedAbility::OnGroundTargetPickCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	K2_EndAbility();
}

void UDkGameplayAbility_GroundTargetedAbility::UnbindGroundTargetMontageEndDelegates()
{
	if (GroundTargetMontageTask)
	{
		GroundTargetMontageTask->OnBlendOut.RemoveAll(this);
		GroundTargetMontageTask->OnCancelled.RemoveAll(this);
		GroundTargetMontageTask->OnCompleted.RemoveAll(this);
		GroundTargetMontageTask->OnInterrupted.RemoveAll(this);
	}
}

void UDkGameplayAbility_GroundTargetedAbility::AddAimingEffect()
{
	AimingGameplayEffectHandle = BP_ApplyGameplayEffectToOwner(AimingGameplayEffectClass);
}

void UDkGameplayAbility_GroundTargetedAbility::RemoveAimingEffect()
{
	if (AimingGameplayEffectHandle.IsValid())
	{
		BP_RemoveGameplayEffectFromOwnerWithHandle(AimingGameplayEffectHandle);
	}
}

void UDkGameplayAbility_GroundTargetedAbility::AddFocusingEffect()
{
	FocusingGameplayEffectHandle = BP_ApplyGameplayEffectToOwner(FocusingGameplayEffectClass);
}

void UDkGameplayAbility_GroundTargetedAbility::RemoveFocusingEffect()
{
	if (FocusingGameplayEffectHandle.IsValid())
	{
		BP_RemoveGameplayEffectFromOwnerWithHandle(FocusingGameplayEffectHandle);
	}
}

void UDkGameplayAbility_GroundTargetedAbility::HandleGroundTargetDataValid(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	OnGroundTargetPicked(TargetDataHandle);
}

void UDkGameplayAbility_GroundTargetedAbility::HandleGroundTargetDataCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	OnGroundTargetPickCancelled(TargetDataHandle);
}
