#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"
#include "GenericTeamAgentInterface.h"

#include "DkAnimNotify_SendTargetGroup.generated.h"

/**
 * @brief Animation notify that performs sphere traces between skeletal mesh socket pairs
 * and broadcasts target hit data as a gameplay event to the owner's Ability System Component.
 *
 * Used during attack montages to detect hit targets and trigger gameplay cues on hit actors.
 */
UCLASS()
class UDkAnimNotify_SendTargetGroup : public UAnimNotify
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to send a gameplay event when this notify is triggered. */
	virtual void Notify(
		USkeletalMeshComponent*			 MeshComp,
		UAnimSequenceBase*				 Animation,
		const FAnimNotifyEventReference& EventReference) override;

private:

	/** 
	 * @brief The gameplay tag to send with the event. 
	 * 
	 * To be set in the editor for each instance of this notify. 
	 */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	FGameplayTag GameplayEventTag;

	/** 
	 * @brief The names of the sockets to use as target locations for the gameplay event.
	 *
	 * To be set in the editor for each instance of this notify.
	 * The attack gameplay ability will perform a trace for each pair of consecutive sockets in this array.
	 */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	TArray<FName> TargetSocketNames;

	/** @brief The gameplay cue tags to send with the event. */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	FGameplayTagContainer TriggerGameplayCueTags;

	/** @brief The radius of the sphere trace to perform between each pair of consecutive sockets. */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	float SphereTraceRadius{ 60.f };

	/** @brief Whether to ignore the owner of the mesh component when performing traces. */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	bool bIgnoreOwner{ true };

	/** @brief The team attitude to check for when determining whether hit actors should be included in the target data. */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	TEnumAsByte<ETeamAttitude::Type> TargetTeamAttitudeToCheck{ ETeamAttitude::Hostile };

	/** @brief Whether to draw debug traces for the sphere traces performed between each pair of consecutive sockets. */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	bool bDrawDebugTraces{ false };

	/** @brief Performs sphere traces between pairs of consecutive sockets and send a gameplay event with target data for hit actors. */
	void SendLocalGameplayCue(const FHitResult& HitResult) const;

};
