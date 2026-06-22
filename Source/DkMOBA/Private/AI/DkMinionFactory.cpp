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

		NewMinion->OnMinionDied.AddUObject(this, &ADkMinionFactory::OnMinionDied);
		++CurrentMinions;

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
		if (CurrentMinions >= MaxMinions)
		{
			// If we've reached the max number of active minions, pause spawning new groups for a short interval 
			// to give time before trying to spawn again, instead of trying every tick
			GetWorldTimerManager().ClearTimer(IntervalSpawnTimerHandle);
			GetWorldTimerManager().SetTimer(IntervalSpawnTimerHandle, this, &ADkMinionFactory::SpawnNewGroup, GroupSpawnPauseInterval, true);
			
			return;
		}
		else
		{
			// If we were previously paused due to reaching max minions, make sure to reset the spawn timer to the regular interval
			if (!GetWorldTimerManager().IsTimerActive(IntervalSpawnTimerHandle) 
				|| GetWorldTimerManager().GetTimerRate(IntervalSpawnTimerHandle) != GroupSpawnInterval)
			{
				GetWorldTimerManager().ClearTimer(IntervalSpawnTimerHandle);
				GetWorldTimerManager().SetTimer(IntervalSpawnTimerHandle, this, &ADkMinionFactory::SpawnNewGroup, GroupSpawnInterval, true);
			}
		}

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
		++CurrentMinions;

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

void ADkMinionFactory::OnMinionDied(ADkAICharacterMinion* Minion)
{
	--CurrentMinions;
}

