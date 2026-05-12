#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DkStormCore.generated.h"

class AAIController;
class UAnimMontage;
class UCameraComponent;
class UDecalComponent;
class USphereComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FDkOnGoalReachedDelegate, AActor* /*FocusedTarget*/, int /*WinningTeamId*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FDkOnTeamInfluencerCountChangedDelegate, int /*TeamOneCount*/, int /*TeamTwoCount*/);

/**
 * @brief The central gameplay actor that moves along the map based on team influence,
 * determining the match outcome.
 *
 * Characters within its influence range shift a team weight that drives the core's
 * movement direction and speed. When the core reaches either team's goal it broadcasts
 * `OnGoalReached` to signal the end of the match.
 */
UCLASS()
class ADkStormCore : public ACharacter
{
	GENERATED_BODY()

public:

	ADkStormCore();

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	virtual void PossessedBy(AController* NewController) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif // WITH_EDITOR

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** 
	 * @brief Returns the current progress of the match
	 *
	 * Represented as a value between 0 and 1 indicating how close the core is to team two's goal.
	 */
	float GetProgress() const;

	FDkOnGoalReachedDelegate OnGoalReached;
	FDkOnTeamInfluencerCountChangedDelegate OnTeamInfluencerCountChanged;

private:	

	/** @brief Sphere component used to detect when new actors enter the core's influence range. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Detection")
	USphereComponent* InfluenceRange;

	/** @brief Radius of the core's influence range. */
	UPROPERTY(EditDefaultsOnly, Category = "Detection")
	float InfluenceRadius{ 1000.f };

	/** @brief Decal component used to visually represent the core's influence range on the ground. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UDecalComponent* GroundDecalComponent;

	/** @brief Camera component used to provide a scene of the core's upon game over. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UCameraComponent* CameraComponent;

	/** @brief Core expansion animation montage. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UAnimMontage* ExpandMontage;

	/** @brief Core captured animation montage. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UAnimMontage* CaptureMontage;

	/** @brief Maximum movement speed of the core. */
	UPROPERTY(EditDefaultsOnly, Category = "Movement")
	float MaxMoveSpeed{ 1000.f };

	/** @brief Function called when a new actor enters the core's influence range. */
	UFUNCTION()
	void OnNewInfluenceInRange(
		UPrimitiveComponent* OverlappedComponent, 
		AActor*	             OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32                OtherBodyIndex, 
		bool                 bFromSweep, 
		const FHitResult&    SweepResult);

	/** @brief Function called when an actor leaves the core's influence range. */
	UFUNCTION()
	void OnNewInfluenceOutRange(
		UPrimitiveComponent* OverlappedComponent,
		AActor*	             OtherActor,
		UPrimitiveComponent* OtherComp,
		int32                OtherBodyIndex);

	/** @brief Updates the core's weight based on the number of actors from each team in its influence range. */
	void UpdateTeamWeight();

	/** @brief Updates the core's goal based on the current team weight. */
	void UpdateGoal();

	void CaptureCore();

	/** @brief Callback for when when the core expansion animation montage finishes playing. */
	void OnCoreExpandFinished();

	/** @brief Called when the core reaches a goal. */
	void GoalReached(int WinningTeamId);

	/** @brief The goal actors to move to when team one is dominant. */
	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamOneGoal;

	/** @brief The goal actors to move to when team two is dominant. */
	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamTwoGoal;

	/** @brief The core actors to capture from team one. */
	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamOneCore;

	/** @brief The core actors to capture from team two. */
	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamTwoCore;

	/** @brief The core to be captured, belonging to the losing team. */
	UPROPERTY(ReplicatedUsing = OnRep_CoreToCapture)
	AActor* CoreToCapture;

	/** @brief Rep notify function for when the core to capture is replicated. */
	UFUNCTION()
	void OnRep_CoreToCapture();

	/** @brief Number of actors from team one in the core's influence range. */
	int TeamOneInfluenceCount;

	/** @brief Number of actors from team two in the core's influence range. */
	int TeamTwoInfluenceCount;

	/** @brief Determines the core's weight based on the number of actors from each team in its influence range. */
	float TeamWeight;

	/** @brief Speed at which the core should move towards the goal. */
	float CoreCapturedSpeed{ 0.f };

	/** @brief Distance between the two goals. */
	float TravelLength{ 0.f };

	/** @brief Reference to the core's AI controller. */
	UPROPERTY()
	AAIController* OwnerAIController;

};
