#include "GAS/DkGameplayAbility_GroundBlast.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"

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

	StartGroundPickTargeting(GroundPickTargetClass, BlastAreaRadius, BlastDistance, BlastTargetMontage);
}

void UDkGameplayAbility_GroundBlast::OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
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
