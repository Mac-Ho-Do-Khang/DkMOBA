#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GenericTeamAgentInterface.h"
#include "DkMinionFactory.generated.h"

class ADkAICharacterMinion;
class APlayerStart;

/**
 * @brief Actor responsible for spawning and managing a pool of AI minions at regular intervals.
 *
 * Cycles through designated spawn spots to distribute minions evenly, assigns them a
 * team ID, and directs them toward a shared goal actor. Revives pooled minions instead
 * of allocating new ones when possible.
 */
UCLASS()
class ADkMinionFactory : public AActor
{
	GENERATED_BODY()
	
public:	

	ADkMinionFactory();

	/** @brief Called when the game starts or when spawned */
	virtual void BeginPlay() override;

	/** @brief Called every frame */
	virtual void Tick(float DeltaTime) override;

private:	

	/** @brief Spawns a number of minions at the factory's spawn spots */
	void SpawnMinions(int SpawnAmount);

	/** @brief The team ID for the minions spawned by this factory */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	FGenericTeamId FactoryTeamId;

	/** @brief Class of minion to spawn */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	TSubclassOf<ADkAICharacterMinion> MinionClass;

	/** @brief Spawn spots for the minions */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	TArray<APlayerStart*> SpawnSpots;
	
	/** @brief Time interval between spawning new groups of minions */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	float GroupSpawnInterval{ 20.f };

	/** @brief Pause interval between trying to spawn new groups again after reaching max limit of active minions */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	float GroupSpawnPauseInterval{ 3.f };

	/** @brief Number of minions to spawn in each group */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	int MinionsPerGroup{ 3 };

	/** @brief Current number of active minions spawned by this factory */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	int CurrentMinions{};

	/** @brief Maximum number of minions that can be active at once */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	int MaxMinions{ 15 };

	/** @brief The goal actor that the spawned minions will move towards */
	UPROPERTY(EditAnywhere, Category = "Spawn")
	AActor* GoalActor;

	/** @brief Pool of minions that can be spawned by this factory */
	UPROPERTY()
	TArray<ADkAICharacterMinion*> MinionPool;

	/** @brief Index of the next spawn spot to use when spawning minions */
	int NextSpawnSpotIndex{ -1 };

	/** @brief Gets the next spawn spot to use when spawning minions, and updates the index for the next call */
	APlayerStart* GetNextSpawnSpot();

	/** @brief Spawns a new group of minions at the factory's spawn spots */
	void SpawnNewGroup();

	/** @brief Timer handle for the interval spawn timer */
	FTimerHandle IntervalSpawnTimerHandle;

	/** @brief Gets the next available minion from the pool */
	ADkAICharacterMinion* GetNextAvailableMinion();

	/** @brief Decrements CurrentMinions when a minion dies */
	void OnMinionDied(ADkAICharacterMinion* Minion);
};
