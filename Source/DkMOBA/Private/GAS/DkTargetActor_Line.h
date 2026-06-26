#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "GenericTeamAgentInterface.h"

#include "DkTargetActor_Line.generated.h"

class UNiagaraComponent;
class USceneComponent;
class USphereComponent;

/**
 * @brief Gameplay Ability Target Actor that performs continuous sphere-trace targeting
 * along a line from the owner.
 *
 * Replicated range shortens dynamically when the trace hits geometry. Produces target
 * data at a configurable interval and visualizes the beam with a Niagara component.
 */
UCLASS()
class ADkTargetActor_Line : public AGameplayAbilityTargetActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:

	ADkTargetActor_Line();

	/** @brief Defines the logic for confirming targeting and continuing with the ability execution. */
	virtual void ConfirmTargetingAndContinue() override;

	/** @brief Configures the settings for the line trace targeting. */
	void ConfigureTargetSettings(
		float          NewRange,
		float          NewRadius,
		float          NewTargetingInterval,
		FGenericTeamId OwnerTeamId,
		bool           bShouldDrawDebug
	);

	/** @brief Overrides the base implementation to return the team ID for this target actor. */
	virtual FGenericTeamId GetGenericTeamId() const override { return TeamId; }

	/** @brief Overrides the base implementation to set the team ID for this target actor. */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override { TeamId = NewTeamID; }

	/** @brief Overrides the base implementation to replicate properties to clients. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** @brief Overrides the base implementation to define the logic for starting targeting with this actor. */
	virtual void StartTargeting(UGameplayAbility* Ability) override;

	/** @brief Overrides the base implementation to define the logic for ticking this actor every frame. */
	virtual void Tick(float DeltaSeconds) override;

	/** @brief Overrides the base implementation to define the logic for when this actor is being destroyed. */
	virtual void BeginDestroy() override;

private:

	/** 
	 * @brief The maximum range for the line trace to detect targets.
	 *
	 * This changes dynamically, depending on what is being hit. 
	 * For example, if it hits a wall, the range will be shortened to the distance to the wall.
	 */
	UPROPERTY(Replicated)
	float Range;

	/** @brief The radius of the sphere used for collision detection along the line trace. */
	UPROPERTY(Replicated)
	float Radius;

	/** @brief The interval in seconds at which the line trace should be performed to detect targets. */
	UPROPERTY()
	float TargetingInterval;

	/** @brief The team ID of the owner actor, used for filtering targets based on team affiliation. */
	UPROPERTY(Replicated)
	FGenericTeamId TeamId;

	/** @brief Whether to draw debug lines and spheres for the line trace and collision detection. */
	UPROPERTY()
	bool bDrawDebug;

	/** @brief The actor that represents the avatar or character using the ability. */
	UPROPERTY(Replicated)
	const AActor* AvatarActor;

	/** @brief The root component for the target actor. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USceneComponent* RootSceneComponent;

	/** @brief The Niagara component used for visual effects along the line. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	UNiagaraComponent* VisualEffectComponent;

	/** @brief The collision component used for detecting targets along the line. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Component")
	USphereComponent* CollisionDetectingComponent;

	/** @brief Name of the Niagara parameter that controls the visual length of the laser beam effect. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Visual")
	FName LengthVisualEffectParameterName{ "Length" };

	/** @brief Timer handle for performing the line trace targeting at regular intervals. */
	FTimerHandle TargetingTimerHandle;

	/** @brief Performs the line trace to check for targets and reports the results back to the ability. */
	void CheckForTargetsAndReport();

	/** 
	 * @brief Updates the line to stop at the first non-friendly target hit, and updates the position of the visual 
	 * effect and collision component accordingly. 
	 */
	void UpdateTargetTrace();

	/** @brief Determines whether the specified actor should be reported as a target based on team affiliation and other factors. */
	bool ShouldReportActorAsTarget(const AActor* ActorToCheck) const;

};
