#pragma once

#include "CoreMinimal.h"
#include "DkGameplayAbilityTypes.generated.h"

class UGameplayEffect;

/**
 * @brief Enum identifying the input binding slot for each gameplay ability.
 *
 * `None` is reserved for passive abilities that have no associated input.
 */
UENUM(BlueprintType)
enum class EDkAbilityInputID : uint8
{
	None  		UMETA(DisplayName = "None"),		// For passive ability
	BasicAttack UMETA(DisplayName = "Basic Attack"),
	Aim 		UMETA(DisplayName = "Aim"),
	Ability1	UMETA(DisplayName = "Ability 1"),
	Ability2	UMETA(DisplayName = "Ability 2"),
	Ability3	UMETA(DisplayName = "Ability 3"),
	Ability4	UMETA(DisplayName = "Ability 4"),
	Ability5	UMETA(DisplayName = "Ability 5"),
	Ability6	UMETA(DisplayName = "Ability 6"),
	Confirm		UMETA(DisplayName = "Confirm"),
	Cancel		UMETA(DisplayName = "Cancel"),
};

/**
 * @brief Data structure pairing a damage Gameplay Effect class with a push velocity applied to targets on hit.
 */
USTRUCT(BlueprintType)
struct FDkGenericDamageEffectDef
{
	GENERATED_BODY()

	FDkGenericDamageEffectDef();

	/** @brief The damage gameplay effect class to apply to hit targets. */
	UPROPERTY(EditAnywhere, Category = "Damage Effect")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	/** @brief The corresponding velocity to apply to hit targets when the damage effect is applied. */
	UPROPERTY(EditAnywhere, Category = "Damage Effect")
	FVector PushVelocity;

};

/**
 * @brief Data table row containing the base stats and growth rates for a specific player character class.
 */
USTRUCT(BlueprintType)
struct FDkPlayerBaseStats : public FTableRowBase
{
	GENERATED_BODY()

	FDkPlayerBaseStats();

	/** @brief The character class associated with these base stats. */
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> CharacterClass;

	UPROPERTY(EditAnywhere)
	float Strength;

	UPROPERTY(EditAnywhere)
	float Intelligence;

	UPROPERTY(EditAnywhere)
	float StrengthGrowthRate;

	UPROPERTY(EditAnywhere)
	float IntelligenceGrowthRate;

	UPROPERTY(EditAnywhere)
	float BaseMaxHealth;

	UPROPERTY(EditAnywhere)
	float BaseMaxMana;

	UPROPERTY(EditAnywhere)
	float BaseDamage;

	UPROPERTY(EditAnywhere)
	float BaseArmor;

	UPROPERTY(EditAnywhere)
	float BaseMoveSpeed;

};