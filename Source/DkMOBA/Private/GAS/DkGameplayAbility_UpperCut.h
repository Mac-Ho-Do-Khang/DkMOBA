#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "DkGameplayAbility_UpperCut.generated.h"

class UAnimMontage;

/**
 * 
 */
UCLASS()
class UDkGameplayAbility_UpperCut : public UDkGameplayAbilityBase
{
	GENERATED_BODY()
	
public:

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*	 ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*			 TriggerEventData) override;

	/** @brief Gets the gameplay tag associated with upper cut launch events. */
	static FGameplayTag GetUpperCutLaunchTag();

private:

	/** @brief The animation montage to play when this ability is activated. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> UpperCutMontage;

	/** @brief Called when the upper cut launch event is received to perform the sphere trace and apply damage effects to hit targets. */
	UFUNCTION()
	void LaunchUpperCut(FGameplayEventData EventData);

	/** @brief The radius of the sphere trace used to detect hit targets for the combo attacks. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float SphereTraceRadius{ 120.f };

	/** @brief The upward launch speed to apply to hit targets of the upper cut. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float UpperCutTargetLaunchSpeed{ 800.f };

	/** @brief The upward launch speed to apply to self when performing the upper cut. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Effect")
	float UpperCutSelfLaunchSpeed{ 200.f };

};
