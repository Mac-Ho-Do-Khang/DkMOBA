#include "GAS/DkGameplayAbility_HealChannel.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitCancel.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "GAS/DkHealZoneActor.h"
#include "GAS/DkTargetActor_GroundPick.h"

void UDkGameplayAbility_HealChannel::ActivateAbility(
	const FGameplayAbilitySpecHandle	 Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData*            TriggerEventData)
{
	if (!HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		K2_EndAbility();
		return;
	}

	StartGroundPickTargeting(GroundPickTargetClass, HealZoneRadius, HealZoneDistance, HealTargetMontage);

	AddAimingEffect();
}

void UDkGameplayAbility_HealChannel::EndAbility(
	const FGameplayAbilitySpecHandle     Handle,
	const FGameplayAbilityActorInfo*     ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	bool                                 bReplicateEndAbility,
	bool                                 bWasCancelled)
{
	StopChanneling();

	if (SpawnedHealZone)
	{
		SpawnedHealZone->Destroy();
		SpawnedHealZone = nullptr;
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UDkGameplayAbility_HealChannel::ConfigureGroundPickTargetActor(ADkTargetActor_GroundPick* SpawnedTargetActor)
{
	SpawnedTargetActor->SetTargetOptions(/*bTargetFriendly=*/true, /*bTargetHostile=*/false);
}

void UDkGameplayAbility_HealChannel::OnGroundTargetPicked(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	RemoveAimingEffect();
	AddFocusingEffect();

	UnbindGroundTargetMontageEndDelegates();

	// This is expected to be a looping channel animation, so its end delegates are intentionally
	// left unbound -- holding ends via the cancel input or mana depletion below.
	if (HasAuthorityOrPredictionKey(CurrentActorInfo, &CurrentActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* HealHoldMontageTask{
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, HealHoldMontage)
		};
		HealHoldMontageTask->ReadyForActivation();
	}

	if (K2_HasAuthority() && HealZoneClass)
	{
		FVector SpawnLocation{ UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle, 1).ImpactPoint };

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = GetAvatarActorFromActorInfo();
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		SpawnedHealZone = GetWorld()->SpawnActor<ADkHealZoneActor>(HealZoneClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams);
		if (SpawnedHealZone)
		{
			SpawnedHealZone->ConfigureHealZone(HealZoneRadius, GetAbilityOwnerTeamId());
		}
	}

	UAbilityTask_WaitCancel* WaitCancelTask{ UAbilityTask_WaitCancel::WaitCancel(this) };
	WaitCancelTask->OnCancel.AddDynamic(this, &UDkGameplayAbility_HealChannel::K2_EndAbility);
	WaitCancelTask->ReadyForActivation();

	StartChanneling();
}

void UDkGameplayAbility_HealChannel::StartChanneling()
{
	if (K2_HasAuthority())
	{
		ManaConsumptionEffectHandle = BP_ApplyGameplayEffectToOwner(ManaConsumptionEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));

		UAbilitySystemComponent* OwnerAbilitySystemComponent{ GetAbilitySystemComponentFromActorInfo() };
		if (OwnerAbilitySystemComponent)
		{
			OwnerAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
				.AddUObject(this, &UDkGameplayAbility_HealChannel::OnManaChanged);
		}

		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(HealTickTimerHandle, this, &UDkGameplayAbility_HealChannel::TickHeal, HealTickInterval, true);
		}
	}
}

void UDkGameplayAbility_HealChannel::StopChanneling()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HealTickTimerHandle);
	}

	UAbilitySystemComponent* OwnerAbilitySystemComponent{ GetAbilitySystemComponentFromActorInfo() };
	if (OwnerAbilitySystemComponent)
	{
		OwnerAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UDkAttributeSet::GetManaAttribute())
			.RemoveAll(this);

		if (ManaConsumptionEffectHandle.IsValid())
		{
			OwnerAbilitySystemComponent->RemoveActiveGameplayEffect(ManaConsumptionEffectHandle);
		}
	}
}

void UDkGameplayAbility_HealChannel::TickHeal()
{
	if (!SpawnedHealZone)
	{
		return;
	}

	for (AActor* TargetActor : SpawnedHealZone->GetActorsInZone())
	{
		if (!TargetActor)
		{
			continue;
		}

		FGameplayAbilityTargetDataHandle TargetDataHandle{
			UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(TargetActor)
		};
		BP_ApplyGameplayEffectToTarget(TargetDataHandle, HealEffectClass, GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo));
	}
}

void UDkGameplayAbility_HealChannel::OnManaChanged(const FOnAttributeChangeData& Data)
{
	UAbilitySystemComponent* OwnerAbilitySystemComponent{ GetAbilitySystemComponentFromActorInfo() };
	if (OwnerAbilitySystemComponent
		&& !OwnerAbilitySystemComponent->CanApplyAttributeModifiers(
				ManaConsumptionEffectClass.GetDefaultObject(),
				GetAbilityLevel(CurrentSpecHandle, CurrentActorInfo),
				MakeEffectContext(CurrentSpecHandle, CurrentActorInfo)
		))
	{
		K2_EndAbility();
	}
}
