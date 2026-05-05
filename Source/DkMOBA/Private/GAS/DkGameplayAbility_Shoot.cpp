#include "GAS/DkGameplayAbility_Shoot.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "GameplayTagsManager.h"
#include "GAS/DkAbilitySystemStatics.h"

UDkGameplayAbility_Shoot::UDkGameplayAbility_Shoot()
{
	ActivationOwnedTags.AddTag(UDkAbilitySystemStatics::GetStatusAimingTag());
}

void UDkGameplayAbility_Shoot::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Activate shoot ability"));

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_WaitGameplayEvent* WaitStartShootingEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkAbilitySystemStatics::GetBasicAttackInputPressedTag())
		};
		WaitStartShootingEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Shoot::OnStartShootingEventReceived);
		WaitStartShootingEventTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitEndShootingEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkAbilitySystemStatics::GetBasicAttackInputReleasedTag())
		};
		WaitEndShootingEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Shoot::OnStopShootingEventReceived);
		WaitEndShootingEventTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitShootingEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkGameplayAbility_Shoot::GetShootingEventTag(), nullptr, false, false)
		};
		WaitShootingEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Shoot::OnShootingEventReceived);
		WaitShootingEventTask->ReadyForActivation();
	}
}

void UDkGameplayAbility_Shoot::InputReleased(
	const FGameplayAbilitySpecHandle     Handle, 
	const FGameplayAbilityActorInfo*     ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	UE_LOG(LogTemp, Warning, TEXT("Input released in shoot ability"));
}

void UDkGameplayAbility_Shoot::OnStopShootingEventReceived(FGameplayEventData Payload)
{
	UE_LOG(LogTemp, Warning, TEXT("Stop shooting event received in shoot ability"));
}

void UDkGameplayAbility_Shoot::OnShootingEventReceived(FGameplayEventData Payload)
{
	UE_LOG(LogTemp, Warning, TEXT("Shooting event received in shoot ability"));
}

FGameplayTag UDkGameplayAbility_Shoot::GetShootingEventTag()
{
	return FGameplayTag::RequestGameplayTag(FName("Ability.Shoot"), false);
}

void UDkGameplayAbility_Shoot::OnStartShootingEventReceived(FGameplayEventData Payload)
{
	UE_LOG(LogTemp, Warning, TEXT("Start shooting event received in shoot ability"));
}
