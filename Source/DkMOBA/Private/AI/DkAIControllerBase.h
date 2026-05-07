#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "GameplayTagContainer.h"

#include "DkAIControllerBase.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UBehaviorTree;

/**
 * @brief Base AI controller that uses sight-based AI perception to track and react to targets.
 *
 * Runs a Behavior Tree upon possession and listens for death and stun status changes
 * on the controlled pawn to pause or resume AI logic accordingly.
 */
UCLASS()
class ADkAIControllerBase : public AAIController
{
	GENERATED_BODY()

public:

	ADkAIControllerBase();

	/** @brief Called when the controller possesses a new pawn. */
	virtual void OnPossess(APawn* NewPawn) override;

	/** @brief Called when the game starts or when spawned. */
	virtual void BeginPlay() override;

private:

	/** @brief The AI perception component responsible for sensing the environment. */
	UPROPERTY(VisibleDefaultsOnly, Category = "AI Perception")
	UAIPerceptionComponent* AIPerceptionComponent;

	/** @brief The sight configuration for the AI perception component. */
	UPROPERTY(VisibleDefaultsOnly, Category = "AI Perception")
	UAISenseConfig_Sight* SightConfig;

	/** @brief The behavior tree asset that defines the AI's behavior. */
	UPROPERTY(EditDefaultsOnly, Category = "AI Behavior")
	UBehaviorTree* BehaviorTree;

	/** @brief The name of the blackboard key used to store the target actor. */
	UPROPERTY(EditDefaultsOnly, Category = "AI Behavior")
	FName TargetBlackboardKeyName{ "Target" };

	/** 
	 * @brief Callback function that is called when the AI perception component updates its perception of a target.
	 * 
	 * @param TargetActor The actor that was perceived or lost perception of.
	 * @param Stimulus The stimulus information related to the perception update, such as whether the target was sensed or lost.
	 */
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* TargetActor, FAIStimulus Stimulus);

	/** 
	 * @brief Callback function that is called when the AI perception component forgets about a target.
	 * 
	 * @param ForgottenActor The actor that was forgotten by the AI perception component
	 */
	UFUNCTION()
	void OnTargetPerceptionForgotten(AActor* ForgottenActor);

	/** 
	 * @brief Callback function that is called when the pawn's death status is updated, allowing the AI to react to the pawn's death.
	 * 
	 * @param CallbackTag The gameplay tag associated with the death status update.
	 * @param NewCount The new count of the death status, which can be used to determine if the pawn is dead or alive.
	 */
	UFUNCTION()
	void OnPawnDeathStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount);

	/** 
	 * @brief Callback function that is called when the pawn's stun status is updated, 
	 * allowing the AI to react to the pawn being stunned or unstunned.
	 * 
	 * @param CallbackTag The gameplay tag associated with the stun status update.
	 * @param NewCount The new count of the stun status, which can be used to determine if the pawn is currently stunned or not.
	 */
	UFUNCTION()
	void OnPawnStunStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount);

	/** @brief Retrieves the current target actor from the blackboard. */
	const UObject* GetCurrentTarget() const;

	/** @brief Retrieves the next hostile actor perceived by the AI perception component. */
	AActor* GetNextPerceivedActor() const;

	/** @brief Sets the current target actor in the blackboard. */
	void SetCurrentTarget(AActor* NewTarget);

	/** @brief Forgets about the specified actor if it is dead, removing it from the AI's perception and blackboard. */
	void ForgetActorIfDead(AActor* ActorToForget);

	/** @brief Clears all perceived actors and disables the AI perception component, effectively resetting the AI's perception. */
	void DisablePerception();

	/** @brief Enables the AI perception component, allowing the AI to perceive actors in the environment again. */
	void EnablePerception();

	/** @brief Whether the pawn controlled by this AI controller is currently dead. */
	bool bIsPawnDead{ false };

};
