#include "GAS/DkGameplayAbility_Heal.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkTargetActor_GroundPick.h"

void UDkGameplayAbility_Heal::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*	 ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*			 TriggerEventData)
{
	if (!HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		return;
	}

	StartGroundPickTargeting(GroundPickTargetClass, HealAreaRadius, HealDistance, HealTargetMontage);
}

void UDkGameplayAbility_Heal::ConfigureGroundPickTargetActor(ADkTargetActor_GroundPick* SpawnedTargetActor)
{
	SpawnedTargetActor->SetTargetOptions(/*bTargetFriendly=*/true, /*bTargetHostile=*/false);
}

void UDkGameplayAbility_Heal::OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	if (K2_HasAuthority())
	{
		BP_ApplyGameplayEffectToTarget(
			TargetDataHandle,
			HealEffectClass,
			GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo)
		);
	}

	FGameplayCueParameters HealGameplayCueParameters;
	HealGameplayCueParameters.Location = UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 1).ImpactPoint;
	HealGameplayCueParameters.RawMagnitude = HealAreaRadius;

	// Trigger the heal gameplay cue
	GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(
		HealGameplayCueTag, HealGameplayCueParameters
	);

	UAnimInstance* OwnerAnimInstance{ GetOwnerAnimInstance() };
	if (OwnerAnimInstance && HealCastMontage)
	{
		OwnerAnimInstance->Montage_Play(HealCastMontage);
	}

	K2_EndAbility();
}
