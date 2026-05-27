#pragma once

#include "CoreMinimal.h"
#include "Framework/DkGameModeBase.h"
#include "DkLobbyGameMode.generated.h"

/**
 * @brief Lobby game mode responsible for pre-match flow before transitioning into gameplay.
 */
UCLASS()
class ADkLobbyGameMode : public ADkGameModeBase
{
	GENERATED_BODY()

public:

	ADkLobbyGameMode();
	
};
