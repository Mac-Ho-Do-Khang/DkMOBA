#include "GAS/DkGameplayAbility_Passive_Die.h"
#include "Engine/OverlapResult.h"
#include "GenericTeamAgentInterface.h"
#include "GAS/DkAbilitySystemStatics.h"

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
		if (KillerActor)
		{
			UE_LOG(LogTemp, Warning, TEXT("Die ability activated. Killer: %s"), *KillerActor->GetName());
		}
	}

	TArray<AActor*> RewardTargets{ GetRewardTargets() };
	for (AActor* RewardTarget : RewardTargets)
	{
		UE_LOG(LogTemp, Warning, TEXT("Applying reward to target: %s"), *RewardTarget->GetName());
	}
}

TArray<AActor*> UDkGameplayAbility_Passive_Die::GetRewardTargets() const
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
