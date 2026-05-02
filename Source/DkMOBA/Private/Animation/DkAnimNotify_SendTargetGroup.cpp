#include "Animation/DkAnimNotify_SendTargetGroup.h"
#include "Abilities/GameplayAbilityTargetTypes.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemGlobals.h"
#include "GameplayCueManager.h"
#include "GameplayEffectTypes.h"
#include "Kismet/KismetSystemLibrary.h"

void UDkAnimNotify_SendTargetGroup::Notify(
	USkeletalMeshComponent*			 MeshComp, 
	UAnimSequenceBase*				 Animation, 
	const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp || !MeshComp->GetOwner())
	{
		return;
	}

	// Need at least 2 sockets to (locations) to perform a trace and send an event with target data.
	if (TargetSocketNames.Num() <= 1)
	{
		return;
	}

	if (!UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner()))
	{
		return;
	}

	FGameplayEventData EventData;
	TSet<AActor*> HitActors;
	AActor* OwnerActor{ MeshComp->GetOwner() };
	const IGenericTeamAgentInterface* OwnerTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(OwnerActor) };

	for (int i{ 1 }; i < TargetSocketNames.Num(); ++i)
	{
		FVector StartLocation{ MeshComp->GetSocketLocation(TargetSocketNames[i - 1]) };
		FVector EndLocation{ MeshComp->GetSocketLocation(TargetSocketNames[i]) };

		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
		ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

		TArray<AActor*> ActorsToIgnore;
		if (bIgnoreOwner)
		{
			ActorsToIgnore.Add(OwnerActor);
		}
		EDrawDebugTrace::Type DebugDrawType{ bDrawDebugTraces ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None };

		TArray<FHitResult> HitResults;

		// Perform a sphere trace for each pair of consecutive sockets and gather hit results.
		UKismetSystemLibrary::SphereTraceMultiForObjects(
			MeshComp,
			StartLocation,
			EndLocation,
			SphereTraceRadius,
			ObjectTypes,
			false,
			ActorsToIgnore,
			DebugDrawType,
			HitResults,
			false
		);

		// Process hit results and send gameplay event for each valid hit.
		for (const FHitResult& HitResult : HitResults)
		{
			AActor* HitActor{ HitResult.GetActor() };
			if (HitActors.Contains(HitActor))
			{
				continue;
			}

			if (OwnerTeamAgentInterface)
			{
				if (OwnerTeamAgentInterface->GetTeamAttitudeTowards(*HitResult.GetActor()) != TargetTeamAttitudeToCheck)
				{
					continue;
				}

				FGameplayAbilityTargetData_SingleTargetHit* TargetHitData{ new FGameplayAbilityTargetData_SingleTargetHit{ HitResult } };
				EventData.TargetData.Add(TargetHitData);
				SendLocalGameplayCue(HitResult);
			}
		}
	}

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		MeshComp->GetOwner(),
		GameplayEventTag,
		EventData
	);
}

void UDkAnimNotify_SendTargetGroup::SendLocalGameplayCue(const FHitResult& HitResult) const
{
	FGameplayCueParameters CueParameters;
	CueParameters.Location = HitResult.ImpactPoint;
	CueParameters.Normal = HitResult.ImpactNormal;

	for (const FGameplayTag& GameplayCueTag : TriggerGameplayCueTags)
	{
		UAbilitySystemGlobals::Get().GetGameplayCueManager()->HandleGameplayCue(
			HitResult.GetActor(),
			GameplayCueTag,
			EGameplayCueEvent::Executed,
			CueParameters
		);
	}
}
