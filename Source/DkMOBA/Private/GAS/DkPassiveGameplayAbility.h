#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "DkPassiveGameplayAbility.generated.h"

/**
 * @brief Base gameplay ability type for passive abilities that activate from gameplay tags instead of player input.
 */
UCLASS()
class UDkPassiveGameplayAbility : public UDkBaseGameplayAbility
{
	GENERATED_BODY()
	
public:

	UDkPassiveGameplayAbility();

	UDkPassiveGameplayAbility(FGameplayTag TriggeringTag);
	
};
