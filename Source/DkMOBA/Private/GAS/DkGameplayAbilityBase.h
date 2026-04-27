#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GenericTeamAgentInterface.h"

#include "DkGameplayAbilityBase.generated.h"

class UAnimInstance;

/**
 * 
 */
UCLASS()
class UDkGameplayAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
	
protected:

	/** 
	 * @brief Helper function to get the owning actor's anim instance. 
	 * 
	 * @return `nullptr` if the owning actor does not have a skeletal mesh component or anim instance. 
	 */
	TObjectPtr<UAnimInstance> GetOwnerAnimInstance() const;

	/**
	 * @brief Helper function to perform a sphere trace for each pair of consecutive target locations 
	 * in the given target data handle and return the hit results.
	 *
	 * @param TargetDataHandle The target data handle containing the target locations.
	 * @param SweepRadius The radius of the sphere trace.
	 * @param bDebugDraw Whether to draw debug visuals for the trace.
	 * @param bIgnoreSelf Whether to ignore the owning actor in the trace.
	 * @return An array of hit results from the sphere traces.
	 */
	TArray<FHitResult> GetHitResultsFromAttackTargetLocationsData(
		const FGameplayAbilityTargetDataHandle& TargetDataHandle,
		float									SweepRadius = 30.f,
		ETeamAttitude::Type						AttitudeToCheck = ETeamAttitude::Hostile,
		bool									bDebugDraw = false,
		bool									bIgnoreSelf = true) const;

};
