#include "GAS/DkGameplayAbility_Combo.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "GameplayTagsManager.h"
#include "GAS/DkAbilitySystemStatics.h"

UDkGameplayAbility_Combo::UDkGameplayAbility_Combo()
{
	AbilityTags.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
	BlockAbilitiesWithTag.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UDkGameplayAbility_Combo::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*	 ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*			 TriggerEventData)
{
	// Not enough resources to activate the ability, or failed to apply cooldowns, etc.
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		// Set up `WaitMontageAndWait` task to play the combo montage and listen for its completion, blend out, 
		// interruption, or cancellation to end the ability.
		UAbilityTask_PlayMontageAndWait* PlayMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ComboMontage)
		};
		PlayMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Combo::K2_EndAbility);
		PlayMontageTask->ReadyForActivation();

		// Set up `WaitGameplayEvent` task to listen for combo change events to update the next attack combo name, 
		// and combo end events to reset the combo state.
		UAbilityTask_WaitGameplayEvent* WaitComboChangedEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetComboChangedEventTag(), nullptr, false, false)
		};
		WaitComboChangedEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Combo::OnComboChangedEventReceived);
		WaitComboChangedEventTask->ReadyForActivation();

		// Set up `WaitGameplayEvent` task to listen for damage events sent by `UDkAnimNotify_SendTargetGroup`.
		// Running this on both server and predicted client enables client-side prediction of damage application:
		// the autonomous proxy applies the effect locally (predicted), while the server applies it authoritatively.
		// GAS reconciles the two via the activation prediction key, eliminating the round-trip delay.
		UAbilityTask_WaitGameplayEvent* WaitTargetLocationsEventReceivedTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetComboTargetLocationEventTag())
		};
		WaitTargetLocationsEventReceivedTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Combo::OnComboTargetLocationsEventReceived);
		WaitTargetLocationsEventReceivedTask->ReadyForActivation();
	}

	NextComboName = NAME_None;
	SetUpWaitInputPressTask();
}

FGameplayTag UDkGameplayAbility_Combo::GetComboChangedEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.Combo.Change");
}

FGameplayTag UDkGameplayAbility_Combo::GetComboEndedEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.Combo.Change.End");
}

FGameplayTag UDkGameplayAbility_Combo::GetComboTargetLocationEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.Combo.Damage");
}

void UDkGameplayAbility_Combo::SetUpWaitInputPressTask()
{
	UAbilityTask_WaitInputPress* WaitInputPressTask{ UAbilityTask_WaitInputPress::WaitInputPress(this) };
	WaitInputPressTask->OnPress.AddDynamic(this, &UDkGameplayAbility_Combo::OnInputPressed);
	WaitInputPressTask->ReadyForActivation();
}

void UDkGameplayAbility_Combo::TryCommitCombo()
{
	if (NextComboName == NAME_None)
	{
		return;
	}

	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentBasicAttackComboSectionName{ OwnerAnimInstance->Montage_GetCurrentSection(ComboMontage) };
		/// @warning The tag is expected to be in the format "Ability.BasicAttack.Combo.Change.[ComboName]"
		/// and sections in the combo montage are expected to be named "[ComboName]" for this to work correctly.
		OwnerAnimInstance->Montage_SetNextSection(CurrentBasicAttackComboSectionName, NextComboName, ComboMontage);
	}
}

TSubclassOf<UGameplayEffect> UDkGameplayAbility_Combo::GetDamageEffectForCurrentCombo() const
{
	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentAttackComboSectionName{ OwnerAnimInstance->Montage_GetCurrentSection(ComboMontage) };
		const TSubclassOf<UGameplayEffect>* FoundDamageEffect{ AttackComboNameDamageEffectMap.Find(CurrentAttackComboSectionName) };
		if (FoundDamageEffect)
		{
			return *FoundDamageEffect;
		}
	}

	return DefaultDamageEffect;
}

void UDkGameplayAbility_Combo::OnComboChangedEventReceived(FGameplayEventData EventData)
{
	FGameplayTag EventTag{ EventData.EventTag };

	// If the combo has ended, reset the next attack combo name and return early to prevent 
	// any further combo changes until the next activation of this ability.
	if (EventTag == GetComboEndedEventTag())
	{
		NextComboName = NAME_None;
		return;
	}

	// Extract the name of the next attack combo from the event tag.
	// by splitting the tag into parts and take the last part as the combo name.
	TArray<FName> TagNameParts;
	UGameplayTagsManager::Get().SplitGameplayTagFName(EventTag, TagNameParts);
	if (TagNameParts.Num() > 0)
	{
		NextComboName = TagNameParts.Last();
	}
}

void UDkGameplayAbility_Combo::OnComboTargetLocationsEventReceived(FGameplayEventData EventData)
{
	int HitResultsCount{ UAbilitySystemBlueprintLibrary::GetDataCountFromTargetData(EventData.TargetData) };

	// Traverse the hit results and apply the appropriate damage gameplay effect to each hit actor based on the current combo state.
	for (int i{}; i < HitResultsCount; ++i)
	{
		FHitResult HitResult{ UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(EventData.TargetData, i) };
		TSubclassOf<UGameplayEffect> CurrentComboDamageEffect{ GetDamageEffectForCurrentCombo() };
		ApplyGameplayEffectToTargetWithHitResult(
			HitResult,
			CurrentComboDamageEffect,
			GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo)
		);
	}
}

void UDkGameplayAbility_Combo::OnInputPressed(float TimeWaited)
{
	SetUpWaitInputPressTask();
	TryCommitCombo();
}
