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
	}

	if (K2_HasAuthority())
	{
		UAbilityTask_WaitGameplayEvent* WaitTargetLocationsEventTask {
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetComboTargetLocationEventTag())
		};
		WaitTargetLocationsEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Combo::OnComboTargetLocationsEventReceived);
		WaitTargetLocationsEventTask->ReadyForActivation();
	}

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
	if (NextAttackComboName == NAME_None)
	{
		return;
	}

	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentAttackComboSectionName{ OwnerAnimInstance->Montage_GetCurrentSection() };
		/// @warning The tag is expected to be in the format "Ability.BasicAttack.Combo.Change.[ComboName]"
		/// and sections in the combo montage are expected to be named "[ComboName]" for this to work correctly.
		OwnerAnimInstance->Montage_SetNextSection(CurrentAttackComboSectionName, NextAttackComboName, ComboMontage);
	}
}

TSubclassOf<UGameplayEffect> UDkGameplayAbility_Combo::GetDamageEffectForCurrentCombo() const
{
	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentAttackComboSectionName{ OwnerAnimInstance->Montage_GetCurrentSection() };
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
		NextAttackComboName = NAME_None;
		return;
	}

	// Extract the name of the next attack combo from the event tag.
	// by splitting the tag into parts and take the last part as the combo name.
	TArray<FName> TagNameParts;
	UGameplayTagsManager::Get().SplitGameplayTagFName(EventTag, TagNameParts);
	if (TagNameParts.Num() > 0)
	{
		NextAttackComboName = TagNameParts.Last();
	}
}

void UDkGameplayAbility_Combo::OnComboTargetLocationsEventReceived(FGameplayEventData EventData)
{
	TArray<FHitResult> HitResults{ GetHitResultsFromAttackTargetLocationsData(EventData.TargetData, SphereTraceRadius, true, true) };

	// Traverse the hit results and apply the appropriate damage gameplay effect to each hit actor based on the current combo state.
	for (const FHitResult& HitResult : HitResults)
	{
		TSubclassOf<UGameplayEffect> CurrentComboDamageEffect{ GetDamageEffectForCurrentCombo() };
		FGameplayEffectSpecHandle DamageEffectSpecHandle{
			MakeOutgoingGameplayEffectSpec(
				CurrentComboDamageEffect, 
				GetAbilityLevel(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo())
			)
		};

		// Pass the hit result as context to the damage effect so that we can retrieve its location and direction
		// for spawning hit impact particle effects
		FGameplayEffectContextHandle EffectContextHandle{ MakeEffectContext(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo()) };
		EffectContextHandle.AddHitResult(HitResult);
		DamageEffectSpecHandle.Data->SetContext(EffectContextHandle);

		ApplyGameplayEffectSpecToTarget(
			GetCurrentAbilitySpecHandle(),
			CurrentActorInfo,
			CurrentActivationInfo,
			DamageEffectSpecHandle,
			UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(HitResult.GetActor())
		);
	}
}

void UDkGameplayAbility_Combo::OnInputPressed(float TimeWaited)
{
	SetUpWaitInputPressTask();
	TryCommitCombo();
}
