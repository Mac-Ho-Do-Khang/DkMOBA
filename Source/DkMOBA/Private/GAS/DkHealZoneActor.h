#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GenericTeamAgentInterface.h"

#include "DkHealZoneActor.generated.h"

class UParticleSystemComponent;
class USphereComponent;

/**
 * @brief Persistent area actor spawned by its owning ability at a picked ground location.
 *
 * Tracks which friendly actors are currently standing inside its detection radius so that the
 * owning ability can periodically query them and apply an effect for as long as the ability is
 * held. This actor never applies gameplay effects itself, it only reports overlap state,
 * keeping effect application inside the ability.
 */
UCLASS()
class ADkHealZoneActor : public AActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:

	ADkHealZoneActor();

	/** @brief Configures the zone's detection radius and the team it should heal. */
	void ConfigureHealZone(float InRadius, const FGenericTeamId& InTeamId);

	/** @brief Get the team ID for this actor. */
	virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }

	/** @brief Set the team ID for this actor. */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamId) override { TeamId = NewTeamId; }

	/** @brief Overrides the replication properties. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** @brief Returns the set of friendly actors currently standing inside the zone. */
	const TSet<AActor*>& GetActorsInZone() const { return ActorsInZone; }

private:

	/** @brief The root scene component for the heal zone. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USceneComponent* RootSceneComponent;

	/** @brief The sphere component used for detecting friendly actors within the zone's radius. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USphereComponent* DetectionSphereComponent;

	/** @brief The particle system component for the heal zone's visual effect. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	UParticleSystemComponent* VisualEffectComponent;

	/** @brief The team ID for this zone, used to determine which actors count as friendly. */
	UPROPERTY(Replicated)
	FGenericTeamId TeamId;

	/** @brief The radius within which the zone will heal actors. */
	UPROPERTY(ReplicatedUsing = OnRep_HealZoneRadius)
	float HealZoneRadius;

	/** @brief Called when the radius variable is replicated to update any necessary state or visuals. */
	UFUNCTION()
	void OnRep_HealZoneRadius();

	/** @brief The set of friendly actors currently standing inside the zone. */
	TSet<AActor*> ActorsInZone;

	/** @brief Called when an actor enters the detection sphere. */
	UFUNCTION()
	void OnNewActorInRange(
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

};
