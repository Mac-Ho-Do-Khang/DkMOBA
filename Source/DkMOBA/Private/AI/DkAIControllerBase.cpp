#include "AI/DkAIControllerBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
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

	SightConfig->SightRadius = 3000.f;		// The distance at which the AI can see other actors
	SightConfig->LoseSightRadius = 3300.f;	// The distance at which the AI will lose sight of actors it has already seen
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

	IGenericTeamAgentInterface* PawnAsTeamAgent { Cast<IGenericTeamAgentInterface>(NewPawn) };
	if (PawnAsTeamAgent)
	{
		SetGenericTeamId(PawnAsTeamAgent->GetGenericTeamId());

		// The AI pawn may already sensed stuffs and acted accordingly before being possessed, so we do a cleanup
		DisablePerception();
		EnablePerception();
	}

	UAbilitySystemComponent* PawnASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(NewPawn) };
	if (PawnASC)
	{
		PawnASC->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusDeadTag())
			.AddUObject(this, &ADkAIControllerBase::OnPawnDeathStatusUpdated);
		PawnASC->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusStunnedTag())
			.AddUObject(this, &ADkAIControllerBase::OnPawnStunStatusUpdated);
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

void ADkAIControllerBase::OnPawnDeathStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (NewCount > 0)
	{
		bIsPawnDead = true;
		GetBrainComponent()->StopLogic("Dead" /* String for reason */);
		DisablePerception();
	}
	else
	{
		bIsPawnDead = false;
		GetBrainComponent()->StartLogic();
		EnablePerception();
	}
}

void ADkAIControllerBase::OnPawnStunStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (bIsPawnDead)
	{
		return;
	}

	if (NewCount > 0)
	{
		GetBrainComponent()->StopLogic("Stunned" /* String for reason */);
	}
	else
	{
		GetBrainComponent()->StartLogic();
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

void ADkAIControllerBase::DisablePerception()
{
	// Age all stimuli to force forgetting
	AIPerceptionComponent->AgeStimuli(TNumericLimits<float>::Max());

	// Disable all senses to prevent new stimuli from being registered
	for (UAIPerceptionComponent::TAISenseConfigConstIterator Iter{ AIPerceptionComponent->GetSensesConfigIterator() }; Iter; ++Iter)
	{
		AIPerceptionComponent->SetSenseEnabled((*Iter)->GetSenseImplementation(), false);
	}

	if (GetBlackboardComponent())
	{
		GetBlackboardComponent()->ClearValue(TargetBlackboardKeyName);
	}
}

void ADkAIControllerBase::EnablePerception()
{
	for (UAIPerceptionComponent::TAISenseConfigConstIterator Iter{ AIPerceptionComponent->GetSensesConfigIterator() }; Iter; ++Iter)
	{
		AIPerceptionComponent->SetSenseEnabled((*Iter)->GetSenseImplementation(), true);
	}
}
