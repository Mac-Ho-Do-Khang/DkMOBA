#pragma once

#include "CoreMinimal.h"
#include "DkGameplayAbilityTypes.generated.h"

class UGameplayEffect;

UENUM(BlueprintType)
enum class EDkAbilityInputID : uint8
{
	None  		UMETA(DisplayName = "None"),		// For passive ability
	BasicAttack UMETA(DisplayName = "Basic Attack"),
	Ability1	UMETA(DisplayName = "Ability 1"),
	Ability2	UMETA(DisplayName = "Ability 2"),
	Ability3	UMETA(DisplayName = "Ability 3"),
	Ability4	UMETA(DisplayName = "Ability 4"),
	Ability5	UMETA(DisplayName = "Ability 5"),
	Ability6	UMETA(DisplayName = "Ability 6"),
	Confirm		UMETA(DisplayName = "Confirm"),
	Cancel		UMETA(DisplayName = "Cancel"),
};

USTRUCT(BlueprintType)
struct FDkGenericDamageEffectDef
{
	GENERATED_BODY()

	/** @brief The damage gameplay effect class to apply to hit targets. */
	UPROPERTY(EditAnywhere, Category = "Damage Effect")
	TSubclassOf<UGameplayEffect> DamageEffectClass;

	/** @brief The corresponding velocity to apply to hit targets when the damage effect is applied. */
	UPROPERTY(EditAnywhere, Category = "Damage Effect")
	FVector PushVelocity;

};