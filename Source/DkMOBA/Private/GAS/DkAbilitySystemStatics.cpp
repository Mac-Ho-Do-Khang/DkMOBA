#include "GAS/DkAbilitySystemStatics.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"

bool UDkAbilitySystemStatics::IsPlayerCharacter(const AActor* Actor)
{
	return DoesActorHaveTag(Actor, GetPlayerRoleTag());
}

bool UDkAbilitySystemStatics::IsActorDead(const AActor* Actor)
{
	return DoesActorHaveTag(Actor, GetStatusDeadTag());
}

bool UDkAbilitySystemStatics::DoesActorHaveTag(const AActor* Actor, const FGameplayTag& TagToCheck)
{
	const IAbilitySystemInterface* ActorASI{ Cast<IAbilitySystemInterface>(Actor) };
	UAbilitySystemComponent* ActorASC{ ActorASI ? ActorASI->GetAbilitySystemComponent() : nullptr };
	return ActorASC && ActorASC->HasMatchingGameplayTag(TagToCheck);
}

bool UDkAbilitySystemStatics::IsAbilityAtMaxLevel(const FGameplayAbilitySpec& AbilitySpec)
{
	/// @note Assuming max level is 4, this can be adjusted as needed or made dynamic based on ability data
	return AbilitySpec.Level >= 4;
}

bool UDkAbilitySystemStatics::CheckCostForAbility(
	const FGameplayAbilitySpec&		AbilitySpec,
	const UAbilitySystemComponent&	AbilitySystemComponent)
{
	if (const UGameplayAbility * AbilityCDO{ AbilitySpec.Ability })
	{
		return AbilityCDO->CheckCost(AbilitySpec.Handle, AbilitySystemComponent.AbilityActorInfo.Get());
	}

	return false;
}

bool UDkAbilitySystemStatics::CheckStaticCostForAbility(
	const UGameplayAbility*		   AbilityCDO, 
	const UAbilitySystemComponent& AbilitySystemComponent)
{
	if (AbilityCDO)
	{
		return AbilityCDO->CheckCost(FGameplayAbilitySpecHandle{}, AbilitySystemComponent.AbilityActorInfo.Get());
	}

	return false;
}

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackAbilityTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack");
}

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackInputPressedTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.InputPressed");
}

FGameplayTag UDkAbilitySystemStatics::GetBasicAttackInputReleasedTag()
{
	return FGameplayTag::RequestGameplayTag("Ability.BasicAttack.InputReleased");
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

FGameplayTag UDkAbilitySystemStatics::GetStatusFocusingTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Focusing");
}

FGameplayTag UDkAbilitySystemStatics::GetStatusAimingCrosshairTag()
{
	return FGameplayTag::RequestGameplayTag("Stats.Aiming.Crosshair");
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

FGameplayTag UDkAbilitySystemStatics::GetAbilityTargetUpdatedTag()
{
	return FGameplayTag::RequestGameplayTag("Target.Updated");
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

float UDkAbilitySystemStatics::GetStaticManaCostForAbility(const UGameplayAbility* Ability)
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

	float ManaCost{};
	/// @warning Assumes that the only cost defined in the cost gameplay effect is mana cost which is a specific designed constraint.
	CostEffect->Modifiers[0].ModifierMagnitude.GetStaticMagnitudeIfPossible(1, ManaCost);
	return FMath::Abs(ManaCost);
}

float UDkAbilitySystemStatics::GetManaCostForAbility(
	const UGameplayAbility*			AbilityCDO,
	const UAbilitySystemComponent&	AbilitySystemComponent,
	int								AbilityLevel)
{
	float ManaCost{};

	if (AbilityCDO)
	{
		if (UGameplayEffect* CostEffect{ AbilityCDO->GetCostGameplayEffect() })
		{
			FGameplayEffectSpecHandle CostEffectSpecHandle{ AbilitySystemComponent.MakeOutgoingSpec(
				CostEffect->GetClass(), AbilityLevel, AbilitySystemComponent.MakeEffectContext()
			) };
			/// @warning Assumes that the only cost defined in the cost gameplay effect is mana cost which is a specific designed constraint.
			CostEffect->Modifiers[0].ModifierMagnitude.AttemptCalculateMagnitude(*CostEffectSpecHandle.Data.Get(), ManaCost);
		}
	}

	return FMath::Abs(ManaCost);
}

float UDkAbilitySystemStatics::GetCooldownDurationForAbility(
	const UGameplayAbility*			AbilityCDO,
	const UAbilitySystemComponent&	AbilitySystemComponent,
	int								AbilityLevel)
{
	float CooldownDuration{};

	if (AbilityCDO)
	{
		if (UGameplayEffect* CooldownEffect{ AbilityCDO->GetCooldownGameplayEffect() })
		{
			FGameplayEffectSpecHandle CooldownEffectSpecHandle{ AbilitySystemComponent.MakeOutgoingSpec(
				CooldownEffect->GetClass(), AbilityLevel, AbilitySystemComponent.MakeEffectContext()
			) };
			CooldownEffect->DurationMagnitude.AttemptCalculateMagnitude(*CooldownEffectSpecHandle.Data.Get(), CooldownDuration);
		}
	}

	return FMath::Abs(CooldownDuration);
}

float UDkAbilitySystemStatics::GetCooldownRemainingForAbility(
	const UGameplayAbility*			AbilityCDO,
	const UAbilitySystemComponent&	AbilitySystemComponent)
{
	if (!AbilityCDO)
	{
		return 0.f;
	}

	UGameplayEffect* CooldownEffect{ AbilityCDO->GetCooldownGameplayEffect() };
	if (!CooldownEffect)
	{
		return 0.f;
	}

	FGameplayEffectQuery CooldownEffectQuery;
	CooldownEffectQuery.EffectDefinition = CooldownEffect->GetClass();

	float CooldownRemaining{};
	FJsonSerializableArrayFloat CooldownRemainingArray{
		AbilitySystemComponent.GetActiveEffectsTimeRemaining(CooldownEffectQuery)
	};

	// Take the longest remaining cooldown time as the cooldown remaining for the ability.
	for (float Remaining : CooldownRemainingArray)
	{
		if (Remaining > CooldownRemaining)
		{
			CooldownRemaining = Remaining;
		}
	}

	return CooldownRemaining;
}
