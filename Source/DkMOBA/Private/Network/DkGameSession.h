#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameSession.h"
#include "DkGameSession.generated.h"

/**
 * @brief Custom game session that hooks player registration and auto-login flow for online sessions.
 */
UCLASS()
class ADkGameSession : public AGameSession
{
	GENERATED_BODY()
	
public:

	/** @brief Called when the game session is initialized. */
	virtual bool ProcessAutoLogin() override;

	/** @brief Called when a player is registered with the game session. */
	virtual void RegisterPlayer(APlayerController* NewPlayer, const FUniqueNetIdRepl& UniqueId, bool bWasFromInvite) override;

	/** @brief Called when a player is unregistered from the game session. */
	virtual void UnregisterPlayer(FName FromSessionName, const FUniqueNetIdRepl& UniqueId) override;

private:
	
	
};
