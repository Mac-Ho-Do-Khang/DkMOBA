#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "GenericTeamAgentInterface.h"

#include "DkTargetActor_BlackHole.generated.h"

class UParticleSystemComponent;
class USceneComponent;
class USphereComponent;

/**
 * @brief Gameplay Ability Target Actor that represents a black hole effect, which pulls in nearby actors within a specified radius.
 */
UCLASS()
class ADkTargetActor_BlackHole : public AGameplayAbilityTargetActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:

	ADkTargetActor_BlackHole();

	/** @brief Configures the black hole's parameters. */
	void ConfigureBlackHole(float InRange, float InPullSpeed, float InDuration, const FGenericTeamId& InTeamId);

	/** @brief Get the team ID for this actor. */
	virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }

	/** @brief Set the team ID for this actor. */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamId) override { TeamId = NewTeamId; }

	/** @brief Overrides the replication properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
private:

	/** @brief The root scene component for the black hole. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USceneComponent* RootSceneComponent;

	/** @brief The sphere component used for detecting actors within the black hole's radius. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USphereComponent* DetectionSphereComponent;

	/** @brief The particle system component for the black hole's visual effect. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	UParticleSystemComponent* VisualEffectComponent;

	/** @brief The team ID for this black hole, used for team-based interactions. */
	UPROPERTY(Replicated)
	FGenericTeamId TeamId;

	/** @brief The radius within which the black hole will affect actors. */
	UPROPERTY(ReplicatedUsing = OnRep_BlackHoleRange)
	float BlackHoleRange;

	/** @brief The speed at which actors are pulled towards the center of the black hole. */
	float BlackHolePullSpeed;

	/** @brief The duration for which the black hole will remain active. */
	float BlackHoleDuration;

	/** @brief Called when an actor enters the detection sphere. */
	UFUNCTION()
	void OnActorInRange(
		UPrimitiveComponent* OverlappedComponent, 
		AActor*              OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32                OtherBodyIndex, 
		bool                 bFromSweep, 
		const FHitResult&    SweepResult);

	/** @brief Called when an actor exits the detection sphere. */
	UFUNCTION()
	void OnActorOutOfRange(
		UPrimitiveComponent* OverlappedComponent, 
		AActor*              OtherActor, 
		UPrimitiveComponent* OtherComp, 
		int32                OtherBodyIndex);

	/** @brief Called when the `BlackHoleRange` variable is replicated to update any necessary state or visuals. */
	UFUNCTION()
	void OnRep_BlackHoleRange();

};
