#include "GAS/DkGameplayAbility_Passive_Die.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "DkAttributeSet.h"
#include "DkPlayerAttributeSet.h"
#include "Engine/OverlapResult.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GenericTeamAgentInterface.h"

UDkGameplayAbility_Passive_Die::UDkGameplayAbility_Passive_Die()
{
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;

	FAbilityTriggerData TriggerData;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	TriggerData.TriggerTag = UDkAbilitySystemStatics::GetStatusDeadTag();
	AbilityTriggers.Add(TriggerData);

	ActivationBlockedTags.AddTag(UDkAbilitySystemStatics::GetStatusStunnedTag());
}

void UDkGameplayAbility_Passive_Die::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle, 
	const FGameplayAbilityActorInfo*	 ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	const FGameplayEventData*			 TriggerEventData)
{
	if (K2_HasAuthority())
	{
		AActor* KillerActor{ TriggerEventData->ContextHandle.GetEffectCauser() };
		if (!KillerActor || !UDkAbilitySystemStatics::IsPlayerCharacter(KillerActor))
		{
			KillerActor = nullptr;
		}

		TArray<AActor*> RewardedTargets{ GetRewardedTargets() };
		if (RewardedTargets.Num() == 0 || !KillerActor)
		{
			K2_EndAbility();
			return;
		}

		// Killer may be out of range of the reward targets (e.g. due to a long-range attack),
		// but should still receive the rewards as they are the one who killed the character.
		if (KillerActor && !RewardedTargets.Contains(KillerActor))
		{
			RewardedTargets.Add(KillerActor);
		}

		bool bVictimExperienceFound{ false };
		float SelfExperience{ GetAbilitySystemComponentFromActorInfo_Ensured()->GetGameplayAttributeValue(
			UDkPlayerAttributeSet::GetExperienceAttribute(), bVictimExperienceFound
		) };
		float TotalExperienceReward{ BaseExperienceReward + (SelfExperience * ExperienceRewardPerVictimExperienceLevel) };
		float TotalGoldReward{ BaseGoldReward + (SelfExperience * GoldRewardPerVictimExperienceLevel) };

		// Allocate reward specifically for the killer
		if (KillerActor)
		{
			float KillerExperienceReward{ TotalExperienceReward * RewardPortionForKiller };
			float KillerGoldReward{ TotalGoldReward * RewardPortionForKiller };

			FGameplayEffectSpecHandle EffectSpecHandle{ MakeOutgoingGameplayEffectSpec(RewardGameplayEffectClass) };
			EffectSpecHandle.Data->SetSetByCallerMagnitude(
				UDkAbilitySystemStatics::GetAttributeExperienceTag(), KillerExperienceReward
			);
			EffectSpecHandle.Data->SetSetByCallerMagnitude(
				UDkAbilitySystemStatics::GetAttributeGoldTag(), KillerGoldReward
			);
			K2_ApplyGameplayEffectSpecToTarget(
				EffectSpecHandle, UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(KillerActor)
			);
		}

		// Allocate remaining reward for allies and the killer as well
		int32 NumAllies{ RewardedTargets.Num() };
		float AllyExperienceReward{ TotalExperienceReward * (1.0f - RewardPortionForKiller) / NumAllies };
		float AllyGoldReward{ TotalGoldReward * (1.0f - RewardPortionForKiller) / NumAllies };

		FGameplayEffectSpecHandle EffectSpecHandle{ MakeOutgoingGameplayEffectSpec(RewardGameplayEffectClass) };
		EffectSpecHandle.Data->SetSetByCallerMagnitude(
			UDkAbilitySystemStatics::GetAttributeExperienceTag(), AllyExperienceReward
		);
		EffectSpecHandle.Data->SetSetByCallerMagnitude(
			UDkAbilitySystemStatics::GetAttributeGoldTag(), AllyGoldReward
		);
		K2_ApplyGameplayEffectSpecToTarget(
			EffectSpecHandle, UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActorArray(RewardedTargets, true)
		);

		K2_EndAbility();
	}
}

TArray<AActor*> UDkGameplayAbility_Passive_Die::GetRewardedTargets() const
{
	TSet<AActor*> OutActors;

	AActor* AvatarActor{ GetAvatarActorFromActorInfo() };
	if (!AvatarActor || !GetWorld())
	{
		return OutActors.Array();
	}

	TArray<FOverlapResult> OverlapResults;

	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECollisionChannel::ECC_Pawn);

	FCollisionShape CollisionShape;
	CollisionShape.SetSphere(RewardRange);

	if (GetWorld()->OverlapMultiByObjectType(
		OverlapResults, AvatarActor->GetActorLocation(), FQuat::Identity, ObjectQueryParams, CollisionShape)
	)
	{
		for (const FOverlapResult& OverlapResult : OverlapResults)
		{
			if (AActor* OverlappedActor = OverlapResult.GetActor())
			{
				const IGenericTeamAgentInterface* OtherTeamAgent{ Cast<IGenericTeamAgentInterface>(OverlappedActor) };
				if (!OtherTeamAgent || OtherTeamAgent->GetTeamAttitudeTowards(*AvatarActor) != ETeamAttitude::Hostile)
				{
					continue;
				}

				if (!UDkAbilitySystemStatics::IsPlayerCharacter(OverlappedActor))
				{
					continue;
				}

				OutActors.Add(OverlappedActor);
			}
		}
	}

	return OutActors.Array();
}
