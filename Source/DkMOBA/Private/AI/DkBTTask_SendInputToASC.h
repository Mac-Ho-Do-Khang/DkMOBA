#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "DkBTTask_SendInputToASC.generated.h"

/**
 * @brief Behavior Tree task that sends a gameplay ability input to the controlled pawn's Ability System Component.
 */
UCLASS()
class UDkBTTask_SendInputToASC : public UBTTaskNode
{
	GENERATED_BODY()

public:

	/** @brief Called once when the task is executed */
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:

	/** @brief The input ID to send to the Ability System Component */
	UPROPERTY(EditAnywhere, Category = "Ability")
	EDkAbilityInputID InputID;
	
};
