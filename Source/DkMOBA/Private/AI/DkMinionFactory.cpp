#include "AI/DkMinionFactory.h"
#include "AI/DkAICharacterMinion.h"
#include "GameFramework/PlayerStart.h"

ADkMinionFactory::ADkMinionFactory()
{
	PrimaryActorTick.bCanEverTick = true;

}

void ADkMinionFactory::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		GetWorldTimerManager().SetTimer(IntervalSpawnTimerHandle, this, &ADkMinionFactory::SpawnNewGroup, GroupSpawnInterval, true);
	}
	
}

void ADkMinionFactory::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADkMinionFactory::SpawnMinions(int SpawnAmount)
{
	for (int i{}; i < SpawnAmount; ++i)
	{
		FTransform SpawnTransform{ GetActorTransform() };
		if (const APlayerStart* NextSpawnSpot{ GetNextSpawnSpot() })
		{
			SpawnTransform = NextSpawnSpot->GetActorTransform();
		}

		ADkAICharacterMinion* NewMinion{ GetWorld()->SpawnActorDeferred<ADkAICharacterMinion>(
			MinionClass, 
			SpawnTransform,
			this,
			nullptr,
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn
		) };

		NewMinion->SetGenericTeamId(FactoryTeamId);
		NewMinion->FinishSpawning(SpawnTransform);
		NewMinion->SetGoal(GoalActor);
		NewMinion->HideOverheadStatsWidget();

		MinionPool.Add(NewMinion);
	}
}

APlayerStart* ADkMinionFactory::GetNextSpawnSpot()
{
	if (SpawnSpots.Num() == 0)
	{
		return nullptr;
	}

	++NextSpawnSpotIndex;

	if (NextSpawnSpotIndex >= SpawnSpots.Num())
	{
		NextSpawnSpotIndex = 0;
	}

	return SpawnSpots[NextSpawnSpotIndex];
}

void ADkMinionFactory::SpawnNewGroup()
{
	int i{ MinionsPerGroup };
	while (i > 0)
	{
		FTransform SpawnTransform{ GetActorTransform() };
		if (const APlayerStart * NextSpawnSpot{ GetNextSpawnSpot() })
		{
			SpawnTransform = NextSpawnSpot->GetActorTransform();
		}

		ADkAICharacterMinion* AvailableMinionToSpawn{ GetNextAvailableMinion() };
		if (!AvailableMinionToSpawn)
		{
			break; // No available minions to spawn, exit the loop
		}

		AvailableMinionToSpawn->SetActorTransform(SpawnTransform);
		AvailableMinionToSpawn->Revive(); // Reset the minion's state to alive

		--i;
	}

	// If we exited the loop early because we ran out of available minions, spawn new ones to fill the pool
	SpawnMinions(i);
}

ADkAICharacterMinion* ADkMinionFactory::GetNextAvailableMinion()
{
	for (ADkAICharacterMinion*& Minion : MinionPool)
	{
		if (!Minion->IsAlive())
		{
			return Minion; // A dead minion is available to be reused
		}
	}

	return nullptr;
}

