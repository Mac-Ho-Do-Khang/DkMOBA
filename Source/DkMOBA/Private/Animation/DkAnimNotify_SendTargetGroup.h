#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"

#include "DkAnimNotify_SendTargetGroup.generated.h"

/**
 * 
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

};
