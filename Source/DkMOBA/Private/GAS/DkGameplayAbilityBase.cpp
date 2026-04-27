#include "GAS/DkGameplayAbilityBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/KismetSystemLibrary.h"

TObjectPtr<UAnimInstance> UDkGameplayAbilityBase::GetOwnerAnimInstance() const
{
	if (USkeletalMeshComponent * OwnerSkeletalMesh{ GetOwningComponentFromActorInfo() })
	{
		return OwnerSkeletalMesh->GetAnimInstance();
	}

	return nullptr;
}

TArray<FHitResult> UDkGameplayAbilityBase::GetHitResultsFromAttackTargetLocationsData(
	const FGameplayAbilityTargetDataHandle& TargetDataHandle,
	float									SweepRadius,
	ETeamAttitude::Type						AttitudeToCheck,
	bool									bDebugDraw,
	bool									bIgnoreSelf) const
{
	TArray<FHitResult> OutHitResults;
	TSet<TObjectPtr<AActor>> HitActors; // Prevent duplicate hit results for the same actor across multiple traces.

	IGenericTeamAgentInterface* OwnerTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(GetAvatarActorFromActorInfo()) };

	for (const TSharedPtr<FGameplayAbilityTargetData>& TargetData : TargetDataHandle.Data)
	{
		FVector StartLocation{ TargetData->GetOrigin().GetTranslation() };
		FVector EndLocation{ TargetData->GetEndPoint() };

		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypesToQuery;
		ObjectTypesToQuery.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

		TArray<TObjectPtr<AActor>> ActorsToIgnore;
		if (bIgnoreSelf && GetOwningActorFromActorInfo())
		{
			ActorsToIgnore.Add(GetOwningActorFromActorInfo());
		}

		EDrawDebugTrace::Type DebugDrawType{ bDebugDraw ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None };

		// Contains hit results for the current trace, which may include:
		// - multiple hits for the same actor if the trace intersects
		// - actors from the same team
		TArray<FHitResult> HitResults;

		UKismetSystemLibrary::SphereTraceMultiForObjects(
			this,
			StartLocation,
			EndLocation,
			SweepRadius,
			ObjectTypesToQuery,
			false,
			ActorsToIgnore,
			DebugDrawType,
			HitResults,
			false
		);

		for (const FHitResult& HitResult : HitResults)
		{
			if (OwnerTeamAgentInterface)
			{
				ETeamAttitude::Type TargetAttitude{ OwnerTeamAgentInterface->GetTeamAttitudeTowards(*HitResult.GetActor()) };
				if (TargetAttitude != AttitudeToCheck)
				{
					continue; // Skip hit results that don't match the specified attitude
				}
			}

			// Ensure only one hit result per actor is added to the output array.
			if (HitResult.GetActor() && !HitActors.Contains(HitResult.GetActor()))
			{
				OutHitResults.Add(HitResult);
				HitActors.Add(HitResult.GetActor());
			}
		}
	}

	return OutHitResults;
}
