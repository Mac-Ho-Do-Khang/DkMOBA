#include "GAS/DkGameplayAbility_UpperCut.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkGameplayAbility_Combo.h"
#include "GameplayTagsManager.h"

UDkGameplayAbility_UpperCut::UDkGameplayAbility_UpperCut()
{
	BlockAbilitiesWithTag.AddTag(UDkAbilitySystemStatics::GetBasicAttackAbilityTag());
}

void UDkGameplayAbility_UpperCut::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*	 ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*			 TriggerEventData) 
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayUpperCutMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, UpperCutMontage) 
		};
		PlayUpperCutMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_UpperCut::K2_EndAbility);
		PlayUpperCutMontageTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitUpperCutLaunchEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetUpperCutLaunchTag())
		};
		WaitUpperCutLaunchEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_UpperCut::LaunchUpperCut);
		WaitUpperCutLaunchEventTask->ReadyForActivation();
	}

	NextUpperCutComboName = NAME_None;
}

FGameplayTag UDkGameplayAbility_UpperCut::GetUpperCutLaunchTag()
{
	return FGameplayTag::RequestGameplayTag(FName("Ability.UpperCut.Launch"));
}

const FDkGenericDamageEffectDef* UDkGameplayAbility_UpperCut::GetDamageEffectDefForCurrentCombo() const
{
	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentUpperCutComboSectionName{ OwnerAnimInstance->Montage_GetCurrentSection(UpperCutMontage) };
		const FDkGenericDamageEffectDef* FoundDamageEffectDef{ UpperCutComboDamageMap.Find(CurrentUpperCutComboSectionName) };
		return FoundDamageEffectDef;
	}

	return nullptr;
}

void UDkGameplayAbility_UpperCut::LaunchUpperCut(FGameplayEventData EventData)
{
	if (K2_HasAuthority())
	{
		// Push self upwards
		PushTarget(GetAvatarActorFromActorInfo(), FVector::UpVector * UpperCutSelfLaunchSpeed);

		// Traverse the hit results and apply the appropriate damage gameplay effect to each hit actor based on the current combo state.
		int HitResultsCount{ UAbilitySystemBlueprintLibrary::GetDataCountFromTargetData(EventData.TargetData) };
		for (int i{}; i < HitResultsCount; ++i)
		{
			FHitResult HitResult{ UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(EventData.TargetData, i) };
			
			// Push hit targets upwards and apply damage effect
			PushTarget(HitResult.GetActor(), FVector::UpVector * UpperCutTargetLaunchSpeed);
			ApplyGameplayEffectToTargetWithHitResult(
				HitResult,
				UpperCutDamageEffect,
				GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo)
			);
		}
	}

	// Listen for the player to press the basic attack input to continue the combo.
	UAbilityTask_WaitGameplayEvent* WaitComboCommitedEventTask{
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkAbilitySystemStatics::GetBasicAttackInputPressedTag())
	};
	WaitComboCommitedEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_UpperCut::OnBasicAttackInputPressedEventReceived);
	WaitComboCommitedEventTask->ReadyForActivation();

	// Listen for combo change events to update the next attack combo name.
	UAbilityTask_WaitGameplayEvent* WaitComboChangedEventTask{
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
			this,
			UDkGameplayAbility_Combo::GetComboChangedEventTag(), /// @note Reuse the same tag as basic attack combo changes
			nullptr, false, false
		)
	};
	WaitComboChangedEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_UpperCut::OnUpperCutComboChangedEventReceived);
	WaitComboChangedEventTask->ReadyForActivation();

	// Listen for combo target location events to apply damage and launch hit targets.
	UAbilityTask_WaitGameplayEvent* WaitTargetLocationsEventReceivedTask{
	UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, 
		UDkGameplayAbility_Combo::GetComboTargetLocationEventTag()) /// @note Reuse the same tag as basic attack combo target locations
	};
	WaitTargetLocationsEventReceivedTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_UpperCut::OnComboTargetLocationsEventReceived);
	WaitTargetLocationsEventReceivedTask->ReadyForActivation();
}

void UDkGameplayAbility_UpperCut::OnUpperCutComboChangedEventReceived(FGameplayEventData EventData)
{
	FGameplayTag EventTag{ EventData.EventTag };

	// If the combo has ended, reset the next attack combo name and return early to prevent 
	// any further combo changes until the next activation of this ability.
	if (EventTag == UDkGameplayAbility_Combo::GetComboEndedEventTag())
	{
		NextUpperCutComboName = NAME_None;
		return;
	}

	// Extract the name of the next attack combo from the event tag.
	// by splitting the tag into parts and take the last part as the combo name.
	TArray<FName> TagNameParts;
	UGameplayTagsManager::Get().SplitGameplayTagFName(EventTag, TagNameParts);
	NextUpperCutComboName = TagNameParts.Last();
}

void UDkGameplayAbility_UpperCut::OnBasicAttackInputPressedEventReceived(FGameplayEventData EventData)
{
	if (NextUpperCutComboName == NAME_None)
	{
		return;
	}

	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentUpperCutComboSectionName{ OwnerAnimInstance->Montage_GetCurrentSection(UpperCutMontage) };
		/// @warning The tag is expected to be in the format "Ability.BasicAttack.Combo.Change.[ComboName]"
		/// and sections in the combo montage are expected to be named "[ComboName]" for this to work correctly.
		OwnerAnimInstance->Montage_SetNextSection(CurrentUpperCutComboSectionName, NextUpperCutComboName, UpperCutMontage);
	}
}

void UDkGameplayAbility_UpperCut::OnComboTargetLocationsEventReceived(FGameplayEventData EventData)
{
	if (!K2_HasAuthority())
	{
		return;
	}

	TArray<FHitResult> HitResults{ GetHitResultsFromAttackTargetLocationsData(
		EventData.TargetData, SphereTraceRadius, ETeamAttitude::Hostile, GetShouldDrawDebugTraces()
	) };

	// Push self upwards
	PushTarget(GetAvatarActorFromActorInfo(), FVector::UpVector * UpperCutComboHoldSpeed);

	const FDkGenericDamageEffectDef* DamageEffectDefForCurrentCombo{ GetDamageEffectDefForCurrentCombo() };
	if (!DamageEffectDefForCurrentCombo)
	{
		return;
	}

	// Push hit targets upwards and apply damage effect
	int HitResultsCount{ UAbilitySystemBlueprintLibrary::GetDataCountFromTargetData(EventData.TargetData) };
	for (int i{}; i < HitResultsCount; ++i)
	{
		FHitResult HitResult{ UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(EventData.TargetData, i) };

		// Create a push velocity relative to the owner's current rotation
		FVector UpperCutPushVelocity{ 
			GetAvatarActorFromActorInfo()->GetActorTransform().TransformVector(DamageEffectDefForCurrentCombo->PushVelocity) 
		};

		PushTarget(HitResult.GetActor(), UpperCutPushVelocity);

		ApplyGameplayEffectToTargetWithHitResult(
			HitResult,
			DamageEffectDefForCurrentCombo->DamageEffectClass,
			GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo)
		);
	}
}
