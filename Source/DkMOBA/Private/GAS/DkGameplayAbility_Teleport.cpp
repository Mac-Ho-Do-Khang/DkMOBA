#include "GAS/DkGameplayAbility_Teleport.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystemComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

void UDkGameplayAbility_Teleport::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!K2_CommitAbility() || !HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		K2_EndAbility();
		return;
	}

	// With a montage, the blink is timed to an animation notify; without one, it happens immediately.
	if (TeleportMontage)
	{
		UAbilityTask_PlayMontageAndWait* PlayTeleportMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, TeleportMontage)
		};
		PlayTeleportMontageTask->OnBlendOut.AddDynamic(this, &UDkGameplayAbility_Teleport::K2_EndAbility);
		PlayTeleportMontageTask->OnCancelled.AddDynamic(this, &UDkGameplayAbility_Teleport::K2_EndAbility);
		PlayTeleportMontageTask->OnCompleted.AddDynamic(this, &UDkGameplayAbility_Teleport::K2_EndAbility);
		PlayTeleportMontageTask->OnInterrupted.AddDynamic(this, &UDkGameplayAbility_Teleport::K2_EndAbility);
		PlayTeleportMontageTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitTeleportStartEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GetTeleportStartEventTag())
		};
		WaitTeleportStartEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Teleport::OnTeleportStartEventReceived);
		WaitTeleportStartEventTask->ReadyForActivation();
	}
	else
	{
		PerformTeleport();
		K2_EndAbility();
	}
}

FGameplayTag UDkGameplayAbility_Teleport::GetTeleportStartEventTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.Teleport.Start");
}

void UDkGameplayAbility_Teleport::OnTeleportStartEventReceived(FGameplayEventData Payload)
{
	PerformTeleport();
}

void UDkGameplayAbility_Teleport::PerformTeleport()
{
	AActor* OwnerAvatarActor{ GetAvatarActorFromActorInfo() };
	if (!OwnerAvatarActor)
	{
		return;
	}

	const FVector PathStart{ OwnerAvatarActor->GetActorLocation() };
	const FVector PathEnd{ PathStart + OwnerAvatarActor->GetActorForwardVector() * TeleportDistance };

	// Resolving targets and applying effects is authority-only; clients see the results replicated back.
	if (K2_HasAuthority())
	{
		TArray<AActor*> ActorsAlongPath;
		GatherActorsAlongPath(PathStart, PathEnd, ActorsAlongPath);
		ApplyEffectsSplitByTeam(ActorsAlongPath, TeleportHostileEffectClass, TeleportFriendlyEffectClass);

		if (TeleportGameplayCueTag.IsValid())
		{
			if (UAbilitySystemComponent* OwnerAbilitySystemComponent{ GetAbilitySystemComponentFromActorInfo() })
			{
				FGameplayCueParameters TeleportCueParameters;
				TeleportCueParameters.Location = PathEnd;
				OwnerAbilitySystemComponent->ExecuteGameplayCue(TeleportGameplayCueTag, TeleportCueParameters);
			}
		}
	}

	// The authority relocates definitively; the owning client also blinks locally so the move feels
	// responsive, and the movement component reconciles the two.
	if (K2_HasAuthority() || IsLocallyControlled())
	{
		OwnerAvatarActor->TeleportTo(PathEnd, OwnerAvatarActor->GetActorRotation());
	}
}

void UDkGameplayAbility_Teleport::GatherActorsAlongPath(const FVector& PathStart, const FVector& PathEnd, TArray<AActor*>& OutActors) const
{
	UWorld* World{ GetWorld() };
	if (!World)
	{
		return;
	}

	FCollisionQueryParams CollisionQueryParams;
	CollisionQueryParams.AddIgnoredActor(GetAvatarActorFromActorInfo());

	FCollisionObjectQueryParams CollisionObjectQueryParams;
	CollisionObjectQueryParams.AddObjectTypesToQuery(ECollisionChannel::ECC_Pawn);

	TArray<FHitResult> HitResults;
	World->SweepMultiByObjectType(
		HitResults,
		PathStart,
		PathEnd,
		FQuat::Identity,
		CollisionObjectQueryParams,
		FCollisionShape::MakeSphere(TeleportPathRadius),
		CollisionQueryParams
	);

	for (const FHitResult& HitResult : HitResults)
	{
		if (AActor* HitActor{ HitResult.GetActor() })
		{
			OutActors.AddUnique(HitActor);
		}
	}

	if (GetShouldDrawDebugTraces())
	{
		DrawDebugLine(World, PathStart, PathEnd, FColor::Cyan, false, 2.f);
	}
}
