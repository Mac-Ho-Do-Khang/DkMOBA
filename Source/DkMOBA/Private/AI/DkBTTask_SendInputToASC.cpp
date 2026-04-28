#include "AI/DkBTTask_SendInputToASC.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"

EBTNodeResult::Type UDkBTTask_SendInputToASC::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* OwnerAIC{ OwnerComp.GetAIOwner() })
	{
		if (UAbilitySystemComponent* OwnerASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OwnerAIC->GetPawn()) })
		{
			OwnerASC->PressInputID((int32)InputID);
			return EBTNodeResult::Succeeded;
		}
	}

	return EBTNodeResult::Failed;
}
