#include "AI/DkAICharacterMinion.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

void ADkAICharacterMinion::BeginPlay()
{
	Super::BeginPlay();

	SetOverheadStatsWidgetVisibility(false, false);
}

void ADkAICharacterMinion::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	Super::SetGenericTeamId(NewTeamID);
	ApplyMeshBasedOnTeamID();
}

void ADkAICharacterMinion::Revive()
{
	ReviveCharacter();
}

void ADkAICharacterMinion::SetGoal(AActor* NewGoal)
{
	if (AAIController* AIController { Cast<AAIController>(GetController()) })
	{
		if (UBlackboardComponent* BlackboardComp { AIController->GetBlackboardComponent() })
		{
			BlackboardComp->SetValueAsObject(GoalKeyName, NewGoal);
		}
	}
}

void ADkAICharacterMinion::ApplyMeshBasedOnTeamID()
{
	USkeletalMesh** FoundMesh{ TeamMeshMap.Find(GetGenericTeamId()) };
	if (FoundMesh && *FoundMesh)
	{
		GetMesh()->SetSkeletalMesh(*FoundMesh);
	}
	else
	{
		GetMesh()->SetSkeletalMesh(DefaultMesh);
	}
}

void ADkAICharacterMinion::OnRep_TeamID()
{
	Super::OnRep_TeamID();
	ApplyMeshBasedOnTeamID();
}

void ADkAICharacterMinion::OnDead()
{
	OnMinionDied.Broadcast(this);
}
