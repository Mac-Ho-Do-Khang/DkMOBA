#include "GAS/DkAbilitySystemStatics.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"

bool UDkAbilitySystemStatics::IsPlayerCharacter(const AActor* Actor)
{
	const IAbilitySystemInterface* ActorASI{ Cast<IAbilitySystemInterface>(Actor) };
	UAbilitySystemComponent* ActorASC{ ActorASI ? ActorASI->GetAbilitySystemComponent() : nullptr };
	return ActorASC && ActorASC->HasMatchingGameplayTag(GetPlayerRoleTag());
}

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackAbilityTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack");
}

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackInputPressedTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.InputPressed");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusDeadTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Dead");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusStunnedTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Stunned");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusAimingTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Aiming");
}

FGameplayTag UDkAbilitySystemStatics::GetCameraShakeGameplayCueTag()
{
	return FGameplayTag::RequestGameplayTag("GameplayCue.CameraShake");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusHealthFullTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Health.Full");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusHealthEmptyTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Health.Empty");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusManaFullTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Mana.Full");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusManaEmptyTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Mana.Empty");
}

FGameplayTag UDkAbilitySystemStatics::GetPlayerRoleTag()
{
	return FGameplayTag::RequestGameplayTag("Role.Player");
}

FGameplayTag UDkAbilitySystemStatics::GetAttributeExperienceTag()
{
	return FGameplayTag::RequestGameplayTag("Attribute.Experience");
}

FGameplayTag UDkAbilitySystemStatics::GetAttributeGoldTag()
{
	return FGameplayTag::RequestGameplayTag("Attribute.Gold");
}

float UDkAbilitySystemStatics::GetStaticCooldownDurationForAbility(const UGameplayAbility* Ability)
{
	if (!Ability)
	{
		return 0.0f;
	}

	const UGameplayEffect* CooldownEffect{ Ability->GetCooldownGameplayEffect() };
	if (!CooldownEffect)
	{
		return 0.0f;
	}

	float CooldownDuration{};
	CooldownEffect->DurationMagnitude.GetStaticMagnitudeIfPossible(1, CooldownDuration);
	return CooldownDuration;
}

float UDkAbilitySystemStatics::GetStaticCostForAbility(const UGameplayAbility* Ability)
{
	if (!Ability)
	{
		return 0.0f;
	}

	const UGameplayEffect* CostEffect{ Ability->GetCostGameplayEffect() };
	if (!CostEffect || CostEffect->Modifiers.Num() == 0)
	{
		return 0.0f;
	}

	float Cost{};
	/// @warning Assumes that the cost is defined only in the first modifier of the cost gameplay effect, 
	/// which is a specific designed constraint. Consider iterating through all modifiers if multiple costs are possible.
	CostEffect->Modifiers[0].ModifierMagnitude.GetStaticMagnitudeIfPossible(1, Cost);
	return FMath::Abs(Cost);
}
