#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "GenericTeamAgentInterface.h"

#include "DkTargetActor_Around.generated.h"

class USceneComponent;
class USphereComponent;

/**
 * @brief Gameplay Ability Target Actor that continuously detects hostile actors within a radius around itself.
 *
 * Meant to be attached to a socket on the owning avatar so the detection volume moves with it.
 * Unlike single-confirmation target actors, this reports a target data broadcast for each new
 * hostile actor it overlaps, allowing the owning ability to react to hits as they happen.
 */
UCLASS()
class ADkTargetActor_Around : public AGameplayAbilityTargetActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:

	ADkTargetActor_Around();

	/** @brief Configures the detection radius and the team this target actor should treat as hostile. */
	void ConfigureDetection(float InDetectionRadius, const FGenericTeamId& InTeamId);

	/** @brief Get the team ID for this actor. */
	virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }

	/** @brief Set the team ID for this actor. */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamId) override { TeamId = NewTeamId; }

	/** @brief Overrides the replication properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:

	/** @brief The root scene component for this actor, used as the attachment point when following a socket. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USceneComponent* RootSceneComponent;

	/** @brief The sphere component used for detecting hostile actors within the radius. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USphereComponent* DetectionSphereComponent;

	/** @brief The team ID for this actor, used for team-based interactions. */
	UPROPERTY(Replicated)
	FGenericTeamId TeamId;

	/** @brief The radius within which hostile actors will be detected. */
	UPROPERTY(ReplicatedUsing = OnRep_DetectionRadius)
	float DetectionRadius;

	/** @brief Called when the radius variable is replicated to update any necessary state or visuals. */
	UFUNCTION()
	void OnRep_DetectionRadius();

	/** @brief Called when an actor enters the detection sphere. Broadcasts target data if the actor is hostile. */
	UFUNCTION()
	void OnNewActorInRange(
		UPrimitiveComponent* OverlappedComponent,
		AActor*              OtherActor,
		UPrimitiveComponent* OtherComp,
		int32                OtherBodyIndex,
		bool                 bFromSweep,
		const FHitResult&    SweepResult);

};
