#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DkNetworkStatics.generated.h"

/**
 * 
 */
UCLASS()
class UDkNetworkStatics : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	/** 
	 * @brief Returns the number of players per team in the game.
	 * 
	 * This is used to determine how many player slots to show in the lobby and how many players to expect in the game.
	 */
	static uint8 GetPlayerCountPerTeam();
	
};
