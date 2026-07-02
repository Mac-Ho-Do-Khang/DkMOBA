#include "GAS/DkBaseGameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkGameplayAbility_Launched.h"
#include "Kismet/KismetSystemLibrary.h"

UDkBaseGameplayAbility::UDkBaseGameplayAbility()
{
	ActivationBlockedTags.AddTag(UDkAbilitySystemStatics::GetStatusStunnedTag());
}

bool UDkBaseGameplayAbility::CanActivateAbility(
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

UAnimInstance* UDkBaseGameplayAbility::GetOwnerAnimInstance() const
{
	if (USkeletalMeshComponent * OwnerSkeletalMesh{ GetOwningComponentFromActorInfo() })
	{
		return OwnerSkeletalMesh->GetAnimInstance();
	}

	return nullptr;
}

TArray<FHitResult> UDkBaseGameplayAbility::GetHitResultsFromAttackTargetLocationsData(
	const FGameplayAbilityTargetDataHandle& TargetDataHandle,
	float									SweepRadius,
	ETeamAttitude::Type						AttitudeToCheck,
	bool									bDebugDraw,
	bool									bIgnoreSelf) const
{
	TArray<FHitResult> OutHitResults;
	TSet<AActor*> HitActors; // Prevent duplicate hit results for the same actor across multiple traces.

	IGenericTeamAgentInterface* OwnerTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(GetAvatarActorFromActorInfo()) };

	for (const TSharedPtr<FGameplayAbilityTargetData>& TargetData : TargetDataHandle.Data)
	{
		FVector StartLocation{ TargetData->GetOrigin().GetTranslation() };
		FVector EndLocation{ TargetData->GetEndPoint() };

		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypesToQuery;
		ObjectTypesToQuery.Add(UEngineTypes::ConvertToObjectType(ECollisionChannel::ECC_Pawn));

		TArray<AActor*> ActorsToIgnore;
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

void UDkBaseGameplayAbility::PushSelf(const FVector& PushVelocity)
{
	if (ACharacter * OwningAvatarCharacter{ GetCachedAvatarCharacter() })
	{
		OwningAvatarCharacter->LaunchCharacter(PushVelocity, true, true);
	}
}

void UDkBaseGameplayAbility::PushTarget(AActor* TargetActor, const FVector& PushVelocity)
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
		UDkGameplayAbility_Launched::GetPassiveLaunchActivationTag(),
		PushEventData
	);
}

void UDkBaseGameplayAbility::PushTargets(const TArray<AActor*>& TargetActors, const FVector& PushVelocity)
{
	for (AActor* TargetActor : TargetActors)
	{
		PushTarget(TargetActor, PushVelocity);
	}
}

void UDkBaseGameplayAbility::PushTargets(const FGameplayAbilityTargetDataHandle& TargetDataHandle, const FVector& PushVelocity)
{
	TArray<AActor*> TargetActors{ UAbilitySystemBlueprintLibrary::GetAllActorsFromTargetData(TargetDataHandle) };
	PushTargets(TargetActors, PushVelocity);
}

void UDkBaseGameplayAbility::PushTargetsFromLocation(const TArray<AActor*>& TargetActors, const FVector& PushOrigin, float PushSpeed)
{
	for (AActor* TargetActor : TargetActors)
	{
		FVector PushDirection{ (TargetActor->GetActorLocation() - PushOrigin).GetSafeNormal() };
		PushTarget(TargetActor, PushDirection * PushSpeed);
	}
}

void UDkBaseGameplayAbility::PushTargetsFromLocation(
	const FGameplayAbilityTargetDataHandle& TargetDataHandle,
	const FVector&                          PushOrigin, 
	float                                   PushSpeed)
{
	TArray<AActor*> TargetActors{ UAbilitySystemBlueprintLibrary::GetAllActorsFromTargetData(TargetDataHandle) };
	PushTargetsFromLocation(TargetActors, PushOrigin, PushSpeed);
}

void UDkBaseGameplayAbility::PushTargetsFromOwnerLocation(const FGameplayAbilityTargetDataHandle& TargetDataHandle, float PushSpeed)
{
	if (AActor* OwnerAvatarActor{ GetAvatarActorFromActorInfo() })
	{
		PushTargetsFromLocation(TargetDataHandle, OwnerAvatarActor->GetActorLocation(), PushSpeed);
	}
}

ACharacter* UDkBaseGameplayAbility::GetCachedAvatarCharacter()
{
	if (!CachedAvatarCharacter)
	{
		CachedAvatarCharacter = Cast<ACharacter>(GetAvatarActorFromActorInfo());
	}

	return CachedAvatarCharacter;
}

void UDkBaseGameplayAbility::ApplyGameplayEffectToTargetWithHitResult(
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

void UDkBaseGameplayAbility::ApplyEffectsSplitByTeam(
	const TArray<AActor*>&       TargetActors,
	TSubclassOf<UGameplayEffect> HostileEffectClass,
	TSubclassOf<UGameplayEffect> FriendlyEffectClass)
{
	for (AActor* TargetActor : TargetActors)
	{
		if (!TargetActor)
		{
			continue;
		}

		TSubclassOf<UGameplayEffect> EffectToApply{ nullptr };
		if (HostileEffectClass && IsActorTeamAttitude(TargetActor, ETeamAttitude::Hostile))
		{
			EffectToApply = HostileEffectClass;
		}
		else if (FriendlyEffectClass && IsActorTeamAttitude(TargetActor, ETeamAttitude::Friendly))
		{
			EffectToApply = FriendlyEffectClass;
		}

		if (!EffectToApply)
		{
			continue;
		}

		BP_ApplyGameplayEffectToTarget(
			UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(TargetActor),
			EffectToApply,
			GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo)
		);
	}
}

AActor* UDkBaseGameplayAbility::GetAimTargetActor(float AimDistance, ETeamAttitude::Type AttitudeToCheck) const
{
	AActor* OwnerAvatarActor{ GetAvatarActorFromActorInfo() };
	if (!OwnerAvatarActor)
	{
		return nullptr;
	}

	FVector ActorLocation;
	FRotator ActorRotation;
	OwnerAvatarActor->GetActorEyesViewPoint(ActorLocation, ActorRotation);
	FVector AimEndLocation{ ActorLocation + ActorRotation.Vector() * AimDistance };

	TArray<FHitResult> HitResults;

	FCollisionQueryParams CollisionQueryParams;
	CollisionQueryParams.AddIgnoredActor(OwnerAvatarActor);

	FCollisionObjectQueryParams CollisionObjectQueryParams;
	CollisionObjectQueryParams.AddObjectTypesToQuery(ECollisionChannel::ECC_Pawn);

	if (bShouldDrawDebugTraces)
	{
		DrawDebugLine(GetWorld(), ActorLocation, AimEndLocation, FColor::Red, false, 2.f);
	}

	if (GetWorld()->LineTraceMultiByObjectType(
		HitResults,
		ActorLocation,
		AimEndLocation,
		CollisionObjectQueryParams,
		CollisionQueryParams
	))
	{
		for (const FHitResult& HitResult : HitResults)
		{
			if (HitResult.GetActor())
			{
				if (IsActorTeamAttitude(HitResult.GetActor(), AttitudeToCheck))
				{
					return HitResult.GetActor(); // Return the first actor that matches the specified attitude
				}
			}
		}
	}

	return nullptr;
}

void UDkBaseGameplayAbility::PlayMontageLocally(UAnimMontage* MontageToPlay)
{
	UAnimInstance* OwnerAnimInstance{ GetOwnerAnimInstance() };
	if (OwnerAnimInstance && !OwnerAnimInstance->Montage_IsPlaying(MontageToPlay))
	{
		OwnerAnimInstance->Montage_Play(MontageToPlay);
	}
}

void UDkBaseGameplayAbility::StopMontageAfterCurrentSection(UAnimMontage* MontageToStop)
{
	if (UAnimInstance * OwnerAnimInstance{ GetOwnerAnimInstance() })
	{
		FName CurrentSectionName{ OwnerAnimInstance->Montage_GetCurrentSection(MontageToStop) };
		OwnerAnimInstance->Montage_SetNextSection(CurrentSectionName, NAME_None, MontageToStop);
	}
}

FGenericTeamId UDkBaseGameplayAbility::GetAbilityOwnerTeamId() const
{
	IGenericTeamAgentInterface* OwnerTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(GetAvatarActorFromActorInfo()) };
	if (OwnerTeamAgentInterface)
	{
		return OwnerTeamAgentInterface->GetGenericTeamId();
	}

	return FGenericTeamId::NoTeam;
}

bool UDkBaseGameplayAbility::IsActorTeamAttitude(AActor* OtherActor, ETeamAttitude::Type AttitudeToCheck) const
{
	IGenericTeamAgentInterface* OwnerTeamAgentInterface{ Cast<IGenericTeamAgentInterface>(GetAvatarActorFromActorInfo()) };
	if (OwnerTeamAgentInterface && OtherActor)
	{
		return OwnerTeamAgentInterface->GetTeamAttitudeTowards(*OtherActor) == AttitudeToCheck;
	}

	return false;
}

void UDkBaseGameplayAbility::SendLocalGameplayEvent(const FGameplayTag& EventTag, const FGameplayEventData& Payload) const
{
	if (UAbilitySystemComponent * OwnerAbilitySystemComponent{ GetAbilitySystemComponentFromActorInfo() })
	{
		OwnerAbilitySystemComponent->HandleGameplayEvent(EventTag, &Payload);
	}
}
