#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "GenericTeamAgentInterface.h"

#include "DkProjectileActor.generated.h"

/**
 * @brief Replicated projectile actor launched by gameplay abilities toward a target or along a direction.
 *
 * Supports both target-tracking and straight-line movement, applies a configurable
 * Gameplay Effect on hit, and self-destructs upon reaching its maximum range.
 */
UCLASS()
class ADkProjectileActor : public AActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:	

	ADkProjectileActor();

	virtual void Tick(float DeltaTime) override;

	virtual void BeginPlay() override;

	/** 
	 * @brief Launches the projectile towards with the specified parameters.
	 * 
	 * @param InSpeed           The speed at which the projectile will travel.
	 * @param InMaxRange        The maximum range the projectile can travel before being destroyed.
	 * @param InTargetActor     The actor that the projectile will target. If null, the projectile will travel in a straight line.
	 * @param InOwnerTeamId     The team ID of the one who launched the projectile, used for team-based interactions.
	 * @param InHitEffectHandle The gameplay effect to apply on hit.
	 */
	void LaunchProjectile(
		float                     InSpeed,
		float                     InMaxRange,
		AActor*                   InTargetActor,
		FGenericTeamId            InOwnerTeamId,
		FGameplayEffectSpecHandle InHitEffectSpecHandle
	);

	/** @brief Overrides the to specify which properties should be replicated. */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/** @brief Overrides the team ID getter for team-based interactions. */
	virtual FGenericTeamId GetGenericTeamId() const override;

	/** @brief Overrides the team ID setter for team-based interactions. */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;

	/** @brief Called when this projectile overlaps another actor, triggering the hit effect and destroying the projectile. */
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

private:

	/** @brief The gameplay tag associated with the projectile hit event, used for triggering hit effects and interactions. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Cue")
	FGameplayTag HitGameplayCueTag;

	/** @brief The team ID of the one who launched the projectile, used for team-based interactions. */
	UPROPERTY(Replicated)
	FGenericTeamId OwnerTeamId;

	/** @brief The direction follow which the projectile moves. */
	UPROPERTY(Replicated)
	FVector MovementDirection;

	/** @brief The speed at which the projectile will travel. */
	UPROPERTY(Replicated)
	float ProjectileSpeed;

	/** @brief The actor that the projectile will target. If null, the projectile will travel in a straight line. */
	UPROPERTY(Replicated)
	AActor* TargetActor;

	/** @brief The gameplay effect to apply on hit. */
	FGameplayEffectSpecHandle HitEffectSpecHandle;

	/** @brief Timer handle for managing the projectile's maximum range. */
	FTimerHandle MaxRangeTimerHandle;

	/** @brief Called when the projectile reaches its maximum range without hitting anything. */
	void OnMaxRangeReached();

	/** @brief Sends a local gameplay cue to the specified target actor with the given hit result. */
	void SendLocalHitGameplayCue(AActor* CueTargetActor, const FHitResult& HitResult);

};
