#include "GAS/DkGameplayAbility_Shoot.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitInputPress.h"
#include "GameplayTagContainer.h"
#include "GameplayTagsManager.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkProjectileActor.h"

UDkGameplayAbility_Shoot::UDkGameplayAbility_Shoot()
{
	ActivationOwnedTags.AddTag(UDkAbilitySystemStatics::GetStatusAimingTag());
	ActivationOwnedTags.AddTag(UDkAbilitySystemStatics::GetStatusAimingCrosshairTag());
}

void UDkGameplayAbility_Shoot::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!K2_CommitAbility())
	{
		K2_EndAbility();
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("Activate shoot ability"));

	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_WaitGameplayEvent* WaitStartShootingEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkAbilitySystemStatics::GetBasicAttackInputPressedTag())
		};
		WaitStartShootingEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Shoot::OnStartShootingEventReceived);
		WaitStartShootingEventTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitEndShootingEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkAbilitySystemStatics::GetBasicAttackInputReleasedTag())
		};
		WaitEndShootingEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Shoot::OnStopShootingEventReceived);
		WaitEndShootingEventTask->ReadyForActivation();

		UAbilityTask_WaitGameplayEvent* WaitShootingEventTask{
			UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, UDkGameplayAbility_Shoot::GetShootingEventTag(), nullptr, false, false)
		};
		WaitShootingEventTask->EventReceived.AddDynamic(this, &UDkGameplayAbility_Shoot::OnShootingEventReceived);
		WaitShootingEventTask->ReadyForActivation();
	}
}

void UDkGameplayAbility_Shoot::InputReleased(
	const FGameplayAbilitySpecHandle     Handle, 
	const FGameplayAbilityActorInfo*     ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	K2_EndAbility();
}

void UDkGameplayAbility_Shoot::EndAbility(
	const FGameplayAbilitySpecHandle     Handle, 
	const FGameplayAbilityActorInfo*     ActorInfo, 
	const FGameplayAbilityActivationInfo ActivationInfo, 
	bool                                 bReplicateEndAbility, 
	bool                                 bWasCancelled)
{
	if (AimedTargetAbilitySystemComponent)
	{
		AimedTargetAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusAimingTag())
			.RemoveAll(this);
		AimedTargetAbilitySystemComponent = nullptr;
	}

	SendLocalGameplayEvent(UDkAbilitySystemStatics::GetAbilityTargetUpdatedTag(), FGameplayEventData{});

	OnStopShootingEventReceived(FGameplayEventData{});

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

FGameplayTag UDkGameplayAbility_Shoot::GetShootingEventTag()
{
	return FGameplayTag::RequestGameplayTag(FName("Ability.Shoot"), false);
}

void UDkGameplayAbility_Shoot::OnStopShootingEventReceived(FGameplayEventData Payload)
{
	if (ShootingMontage)
	{
		StopMontageAfterCurrentSection(ShootingMontage);
	}

	StopAimTargetUpdateTimer();
}

void UDkGameplayAbility_Shoot::OnShootingEventReceived(FGameplayEventData Payload)
{
	if (K2_HasAuthority())
	{
		AActor* OwnerAvatarActor{ GetAvatarActorFromActorInfo() };
		if (!OwnerAvatarActor || !ProjectileClass)
		{
			return;
		}

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = OwnerAvatarActor;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		FVector SpawnSocketLocation{ OwnerAvatarActor->GetActorLocation() };
		USkeletalMeshComponent* MeshComp{ GetOwningComponentFromActorInfo() };
		if (MeshComp)
		{
			TArray<FName> OutSocketNames;
			UGameplayTagsManager::Get().SplitGameplayTagFName(Payload.EventTag, OutSocketNames);
			if (OutSocketNames.Num() != 0)
			{
				FName SocketName{ OutSocketNames.Last() };
				/// @warning Only works properly if the socket name in the skeletal mesh matches exactly the last part of the
				/// gameplay tag sent by the animation notify. If the notify sends the tag "Ability.Shoot.RightHand", the 
				/// socket name in the skeletal mesh must be "RightHand".
				SpawnSocketLocation = MeshComp->GetSocketLocation(SocketName);
			}
		}

		ADkProjectileActor* SpawnedProjectile{
			GetWorld()->SpawnActor<ADkProjectileActor>(ProjectileClass, SpawnSocketLocation, OwnerAvatarActor->GetActorRotation(), SpawnParams)
		};
		if (SpawnedProjectile)
		{
			SpawnedProjectile->LaunchProjectile(
				ShootProjectileSpeed,
				ShootProjectileMaxRange,
				GetAimTargetActorIfValid(),
				GetAbilityOwnerTeamId(),
				MakeOutgoingGameplayEffectSpec(ShootProjectileHitEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo))
			);
		}
	}
}

void UDkGameplayAbility_Shoot::OnStartShootingEventReceived(FGameplayEventData Payload)
{
	if (HasAuthority(&CurrentActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayShootingMontageTask{ 
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ShootingMontage)
		};
		PlayShootingMontageTask->ReadyForActivation();
	}
	else
	{
		PlayMontageLocally(ShootingMontage);
	}

	FindAimTargetActor();
	StartAimTargetUpdateTimer();
}

AActor* UDkGameplayAbility_Shoot::GetAimTargetActorIfValid() const
{
	if (HasValidAimedTarget())
	{
		return AimedTargetActor;
	}

	return nullptr;
}

void UDkGameplayAbility_Shoot::FindAimTargetActor()
{
	if (HasValidAimedTarget())
	{
		return;
	}

	if (AimedTargetAbilitySystemComponent)
	{
		AimedTargetAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusAimingTag())
			.RemoveAll(this);
		AimedTargetAbilitySystemComponent = nullptr;
	}

	AActor* NewAimTargetActor{ GetAimTargetActor(10000.f) };
	if (NewAimTargetActor)
	{
		AimedTargetAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(NewAimTargetActor);
		if (AimedTargetAbilitySystemComponent)
		{
			AimedTargetActor = NewAimTargetActor;
			AimedTargetAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusDeadTag())
				.AddUObject(this, &UDkGameplayAbility_Shoot::OnAimedTargetDied);
		}
	}

	FGameplayEventData EventData;
	EventData.Target = AimedTargetActor;
	SendLocalGameplayEvent(UDkAbilitySystemStatics::GetAbilityTargetUpdatedTag(), EventData);
}

void UDkGameplayAbility_Shoot::StartAimTargetUpdateTimer()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(
			AimTargetUpdateTimerHandle,
			this,
			&UDkGameplayAbility_Shoot::FindAimTargetActor,
			AimTargetUpdateInterval,
			true
		);
	}
}

void UDkGameplayAbility_Shoot::StopAimTargetUpdateTimer()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(AimTargetUpdateTimerHandle);
	}
}

bool UDkGameplayAbility_Shoot::HasValidAimedTarget() const
{
	if (!AimedTargetActor
		|| UDkAbilitySystemStatics::IsActorDead(AimedTargetActor)
		|| !IsAimedTargetInRange())
	{
		return false;
	}

	return true;
}

bool UDkGameplayAbility_Shoot::IsAimedTargetInRange() const
{
	if (!AimedTargetActor)
	{
		return false;
	}

	double DistanceToTarget{ 
		FVector::Distance(GetAvatarActorFromActorInfo()->GetActorLocation(), AimedTargetActor->GetActorLocation()) 
	};

	return DistanceToTarget <= ShootProjectileMaxRange;
}

void UDkGameplayAbility_Shoot::OnAimedTargetDied(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (NewCount > 0)
	{
		FindAimTargetActor();
	}
}
