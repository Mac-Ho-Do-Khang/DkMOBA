#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "DkGameplayAbilityBase.generated.h"

class UAnimInstance;

/**
 * 
 */
UCLASS()
class UDkGameplayAbilityBase : public UGameplayAbility
{
	GENERATED_BODY()
	
protected:

	/** 
	 * @brief Helper function to get the owning actor's anim instance. 
	 * 
	 * @return `nullptr` if the owning actor does not have a skeletal mesh component or anim instance. 
	 */
	TObjectPtr<UAnimInstance> GetOwnerAnimInstance() const;

};
