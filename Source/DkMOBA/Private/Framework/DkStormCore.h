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
 *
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

	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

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

	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UAnimMontage* ExpandMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UAnimMontage* CaptureMontage;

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

	void OnCoreExpandFinished();

	void GoalReached(int WinningTeamId);

	/** @brief The goal actors to move to when team one is dominant. */
	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamOneGoal;

	/** @brief The goal actors to move to when team two is dominant. */
	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamTwoGoal;

	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamOneCore;

	UPROPERTY(EditAnywhere, Category = "Team")
	AActor* TeamTwoCore;

	UPROPERTY(ReplicatedUsing = OnRep_CoreToCapture)
	AActor* CoreToCapture;

	UFUNCTION()
	void OnRep_CoreToCapture();

	/** @brief Number of actors from team one in the core's influence range. */
	int TeamOneInfluenceCount;

	/** @brief Number of actors from team two in the core's influence range. */
	int TeamTwoInfluenceCount;

	/** @brief Determines the core's weight based on the number of actors from each team in its influence range. */
	float TeamWeight;

	float CoreCapturedSpeed{ 0.f };

	/** @brief Reference to the core's AI controller. */
	UPROPERTY()
	AAIController* OwnerAIController;

};
