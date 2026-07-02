#include "GAS/DkAbilityTask_ChannelResource.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"

UDkAbilityTask_ChannelResource* UDkAbilityTask_ChannelResource::ChannelResource(
	UGameplayAbility*            OwningAbility,
	TSubclassOf<UGameplayEffect> ConsumptionEffectClass,
	FGameplayAttribute           ResourceAttribute)
{
	UDkAbilityTask_ChannelResource* ChannelTask{ NewAbilityTask<UDkAbilityTask_ChannelResource>(OwningAbility) };
	ChannelTask->ConsumptionEffectClass = ConsumptionEffectClass;
	ChannelTask->ResourceAttribute      = ResourceAttribute;
	return ChannelTask;
}

void UDkAbilityTask_ChannelResource::Activate()
{
	Super::Activate();

	if (!Ability || !ConsumptionEffectClass)
	{
		return;
	}

	const FGameplayAbilityActorInfo* ActorInfo{ Ability->GetCurrentActorInfo() };
	CachedAbilitySystemComponent = ActorInfo ? ActorInfo->AbilitySystemComponent.Get() : nullptr;
	if (!CachedAbilitySystemComponent)
	{
		return;
	}

	// Draining the resource and monitoring it for depletion are authority-only concerns; the owning client
	// observes the resulting attribute changes and the eventual ability end replicated back from the server.
	if (!CachedAbilitySystemComponent->IsOwnerActorAuthoritative())
	{
		return;
	}

	FGameplayEffectContextHandle EffectContext{ CachedAbilitySystemComponent->MakeEffectContext() };
	FGameplayEffectSpecHandle ConsumptionSpecHandle{
		CachedAbilitySystemComponent->MakeOutgoingSpec(ConsumptionEffectClass, Ability->GetAbilityLevel(), EffectContext)
	};
	if (ConsumptionSpecHandle.IsValid())
	{
		ConsumptionEffectHandle = CachedAbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*ConsumptionSpecHandle.Data.Get());
	}

	CachedAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(ResourceAttribute)
		.AddUObject(this, &UDkAbilityTask_ChannelResource::OnResourceAttributeChanged);
}

void UDkAbilityTask_ChannelResource::OnResourceAttributeChanged(const FOnAttributeChangeData& Data)
{
	if (!CachedAbilitySystemComponent || !ConsumptionEffectClass || !Ability)
	{
		return;
	}

	if (!CachedAbilitySystemComponent->CanApplyAttributeModifiers(
			ConsumptionEffectClass.GetDefaultObject(),
			Ability->GetAbilityLevel(),
			CachedAbilitySystemComponent->MakeEffectContext()))
	{
		if (ShouldBroadcastAbilityTaskDelegates())
		{
			OnResourceDepleted.Broadcast();
		}
	}
}

void UDkAbilityTask_ChannelResource::OnDestroy(bool bInOwnerFinished)
{
	if (CachedAbilitySystemComponent)
	{
		CachedAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(ResourceAttribute).RemoveAll(this);

		if (ConsumptionEffectHandle.IsValid())
		{
			CachedAbilitySystemComponent->RemoveActiveGameplayEffect(ConsumptionEffectHandle);
		}
	}

	Super::OnDestroy(bInOwnerFinished);
}
