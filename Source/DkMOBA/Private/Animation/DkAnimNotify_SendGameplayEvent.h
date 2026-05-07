#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"

#include "DkAnimNotify_SendGameplayEvent.generated.h"

/**
 * @brief Animation notify that sends a gameplay event to the owner's Ability System Component when triggered.
 *
 * @note In order to assure instanced anim notifies trigger strictly at the right time:
 * Select the notifies -> Event -> Montage Tick Type -> Branching Point
 */
UCLASS()
class UDkAnimNotify_SendGameplayEvent : public UAnimNotify
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to send a gameplay event when this notify is triggered. */
	virtual void Notify(
		USkeletalMeshComponent*			 MeshComp, 
		UAnimSequenceBase*				 Animation, 
		const FAnimNotifyEventReference& EventReference) override;
	
private:

	/** @brief The gameplay tag to send with the event. To be set in the editor for each instance of this notify. */
	UPROPERTY(EditAnywhere, Category = "Gameplay Ability")
	FGameplayTag GameplayEventTag;

	/** @brief Overrides the base implementation to return the name of the gameplay event tag for display in the editor. */
	virtual FString GetNotifyName_Implementation() const override;

};
