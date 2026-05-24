#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "DkPassiveGameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class UDkPassiveGameplayAbility : public UDkBaseGameplayAbility
{
	GENERATED_BODY()
	
public:

	UDkPassiveGameplayAbility();

	UDkPassiveGameplayAbility(FGameplayTag TriggeringTag);
	
};
