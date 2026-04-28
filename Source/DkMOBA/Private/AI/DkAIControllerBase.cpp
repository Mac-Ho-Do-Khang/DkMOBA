#include "AI/DkAIControllerBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/DkCharacterBase.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

ADkAIControllerBase::ADkAIControllerBase()
{
	AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComponent"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = false;

	SightConfig->SightRadius = 1000.f;		// The distance at which the AI can see other actors
	SightConfig->LoseSightRadius = 1200.f;	// The distance at which the AI will lose sight of actors it has already seen
	SightConfig->PeripheralVisionAngleDegrees = 180.f; // Full range vision (front and back)

	SightConfig->SetMaxAge(5.f);			// The time after which the AI will forget about actors it has seen

	AIPerceptionComponent->ConfigureSense(*SightConfig);
	AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ADkAIControllerBase::OnTargetPerceptionUpdated);
	/// @note Need to turn on Project Settings -> Engine - AI System -> Forgot Stale Actors for `OnTargetPerceptionForgotten` to trigger
	AIPerceptionComponent->OnTargetPerceptionForgotten.AddDynamic(this, &ADkAIControllerBase::OnTargetPerceptionForgotten);
}

void ADkAIControllerBase::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);
	SetGenericTeamId(FGenericTeamId(1));

	IGenericTeamAgentInterface* PawnAsTeamAgent { Cast<IGenericTeamAgentInterface>(NewPawn) };
	if (PawnAsTeamAgent)
	{
		PawnAsTeamAgent->SetGenericTeamId(GetGenericTeamId());
	}
}

void ADkAIControllerBase::BeginPlay()
{
	Super::BeginPlay();

	if (BehaviorTree)
	{
		RunBehaviorTree(BehaviorTree);
	}
}

void ADkAIControllerBase::OnTargetPerceptionUpdated(AActor* TargetActor, FAIStimulus Stimulus)
{
	if (Stimulus.WasSuccessfullySensed())
	{
		if (!GetCurrentTarget())
		{
			SetCurrentTarget(TargetActor);
		}
	}
	else
	{
		ForgetActorIfDead(TargetActor);
	}
}

void ADkAIControllerBase::OnTargetPerceptionForgotten(AActor* ForgottenActor)
{
	if (GetCurrentTarget() == ForgottenActor)
	{
		SetCurrentTarget(GetNextPerceivedActor());
	}
}

const TObjectPtr<UObject> ADkAIControllerBase::GetCurrentTarget() const
{
	return GetBlackboardComponent()->GetValueAsObject(TargetBlackboardKeyName);
}

TObjectPtr<AActor> ADkAIControllerBase::GetNextPerceivedActor() const
{
	if (PerceptionComponent)
	{
		TArray<AActor*> PerceivedActors;
		PerceptionComponent->GetPerceivedHostileActors(PerceivedActors);
		if (PerceivedActors.Num() > 0)
		{
			return PerceivedActors[0];
		}
	}

	return nullptr;
}

void ADkAIControllerBase::SetCurrentTarget(AActor* NewTarget)
{
	if (NewTarget)
	{
		GetBlackboardComponent()->SetValueAsObject(TargetBlackboardKeyName, NewTarget);
	}
	else
	{
		GetBlackboardComponent()->ClearValue(TargetBlackboardKeyName);
	}
}

void ADkAIControllerBase::ForgetActorIfDead(AActor* ActorToForget)
{
	const UAbilitySystemComponent* ActorASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(ActorToForget) };
	if (!ActorASC)
	{
		return;
	}

	if (ActorASC->HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusDeadTag()))
	{
		for (UAIPerceptionComponent::TActorPerceptionContainer::TIterator Iter{ AIPerceptionComponent->GetPerceptualDataIterator()}; Iter; ++Iter)
		{
			if (Iter->Key != ActorToForget)
			{
				continue;
			}

			for (FAIStimulus& Stimulus : Iter->Value.LastSensedStimuli)
			{
				// Trigger the forgetting mechanism by setting the stimulus age to a very large value
				Stimulus.SetStimulusAge(TNumericLimits<float>::Max());
			}
		}
	}
}
