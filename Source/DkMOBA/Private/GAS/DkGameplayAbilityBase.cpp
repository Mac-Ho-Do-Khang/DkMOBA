#include "GAS/DkGameplayAbilityBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkGameplayAbility_Passive_Launch.h"
#include "Kismet/KismetSystemLibrary.h"

UDkGameplayAbilityBase::UDkGameplayAbilityBase()
{
	ActivationBlockedTags.AddTag(UDkAbilitySystemStatics::GetStatusStunnedTag());
}

bool UDkGameplayAbilityBase::CanActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayTagContainer*	 SourceTags,
	const FGameplayTagContainer*	 TargetTags,
	OUT   FGameplayTagContainer*	 OptionalRelevantTags) const
{
	FGameplayAbilitySpec* AbilitySpec{ ActorInfo->AbilitySystemComponent->FindAbilitySpecFromHandle(Handle) };
	
	if (AbilitySpec &&AbilitySpec->Level <= 0)
	{
		return false;
	}

	return Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags);
}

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

void UDkGameplayAbilityBase::PushSelf(const FVector& PushVelocity)
{
	if (ACharacter * OwningAvatarCharacter{ GetCachedAvatarCharacter() })
	{
		OwningAvatarCharacter->LaunchCharacter(PushVelocity, true, true);
	}
}

void UDkGameplayAbilityBase::PushTarget(AActor* TargetActor, const FVector& PushVelocity)
{
	if (!TargetActor)
	{
		return;
	}

	FGameplayAbilityTargetData_SingleTargetHit* HitData{ new FGameplayAbilityTargetData_SingleTargetHit() };
	FHitResult PushHitResult;
	PushHitResult.ImpactNormal = PushVelocity;
	HitData->HitResult = PushHitResult;

	FGameplayEventData PushEventData;
	PushEventData.TargetData.Add(HitData);

	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
		TargetActor, 
		UDkGameplayAbility_Passive_Launch::GetPassiveLaunchActivationTag(),
		PushEventData
	);
}

void UDkGameplayAbilityBase::PushTargets(const TArray<AActor*>& TargetActors, const FVector& PushVelocity)
{
	for (AActor* TargetActor : TargetActors)
	{
		PushTarget(TargetActor, PushVelocity);
	}
}

void UDkGameplayAbilityBase::PushTargets(const FGameplayAbilityTargetDataHandle& TargetDataHandle, const FVector& PushVelocity)
{
	TArray<AActor*> TargetActors{ UAbilitySystemBlueprintLibrary::GetAllActorsFromTargetData(TargetDataHandle) };
	PushTargets(TargetActors, PushVelocity);
}

TObjectPtr<ACharacter> UDkGameplayAbilityBase::GetCachedAvatarCharacter()
{
	if (!CachedAvatarCharacter)
	{
		CachedAvatarCharacter = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	}

	return CachedAvatarCharacter;
}

void UDkGameplayAbilityBase::ApplyGameplayEffectToTargetWithHitResult(
	const FHitResult&			 HitResult, 
	TSubclassOf<UGameplayEffect> GameplayEffectClass, 
	int32						 GameplayEffectLevel)
{
	FGameplayEffectSpecHandle DamageEffectSpecHandle{
		MakeOutgoingGameplayEffectSpec(GameplayEffectClass, GameplayEffectLevel)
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
