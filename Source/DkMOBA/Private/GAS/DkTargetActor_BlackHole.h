#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "GenericTeamAgentInterface.h"

#include "DkTargetActor_BlackHole.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;
class UParticleSystemComponent;
class USceneComponent;
class USphereComponent;

/**
 * @brief Gameplay Ability Target Actor that represents a black hole effect, which pulls in nearby actors within a specified radius.
 * 
 * @todo: Adjust `VisualEffectComponent` based on `BlackHoleRadius`.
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

	/** @brief Overrides the base implementation to define the logic for starting targeting with this actor. */
	virtual void StartTargeting(UGameplayAbility* Ability) override;

	/** @brief Overrides the base implementation to define the logic for ticking this actor while it is active. */
	virtual void Tick(float DeltaTime) override;

	/** @brief Overrides the base implementation to define the logic for confirming targeting and continuing with the ability execution. */
	virtual void ConfirmTargetingAndContinue() override;

	/** @brief Overrides the base implementation to define the logic for canceling targeting and cleaning up any active effects. */
	virtual void CancelTargeting() override;
	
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

	/** @brief The Niagara system used for the pulling visual effect on affected actors. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	UNiagaraSystem* PullVisualEffect;

	/** @brief The name of the parameter in the Niagara system that will be set to the target actor's location for the pulling effect. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName PullVisualEffectOriginVariableName{ "Origin" };

	/** @brief The team ID for this black hole, used for team-based interactions. */
	UPROPERTY(Replicated)
	FGenericTeamId TeamId;

	/** @brief The radius within which the black hole will affect actors. */
	UPROPERTY(ReplicatedUsing = OnRep_BlackHoleRange)
	float BlackHoleRadius;

	/** @brief The speed at which actors are pulled towards the center of the black hole. */
	float BlackHolePullSpeed;

	/** @brief The duration for which the black hole will remain active. */
	float BlackHoleDuration;

	/** @brief Timer handle for managing the duration of the black hole effect. */
	FTimerHandle BlackHoleDurationTimerHandle;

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

	/** @brief Called when the `BlackHoleRange` variable is replicated to update any necessary state or visuals. */
	UFUNCTION()
	void OnRep_BlackHoleRange();

	/** @brief Adds an actor to the list of affected targets and spawn the corresponding pulling visual effect. */
	void TryAddAffectedTargetActor(AActor* TargetActor);

	/** @brief Removes an actor from the list of affected targets and destroys the corresponding pulling visual effect. */
	void RemoveAffectedTargetActor(AActor* TargetActor);

	/** @brief A map to keep track of actors currently affected by the black hole and their corresponding Niagara pulling vfx. */
	TMap<AActor*, UNiagaraComponent*> PulledActorsToVisualEffectMap;

	/** @brief Stops the black hole effect, clearing affected actors and visual effects. */
	void StopBlackHole();

};
