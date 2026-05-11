#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "DkGameInstance.generated.h"

/**
 * @note Need to configure Edit -> Project Settings -> Project - Maps & Modes -> Game Instance Class: Blueprint subclassed from this class.
 */
UCLASS()
class UDkGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:

	void StartMatch();

private:

	/** @brief The main menu level to load when the game starts. */
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> MainMenuLevel;

	/** @brief The lobby level to load when the player starts a match. */
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> LobbyLevel;

	/** @brief The game level to load when the match starts. */
	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> GameLevel;

	/** @brief Loads the specified level and listens for incoming connections. */
	void LoadLevelAndListen(TSoftObjectPtr<UWorld> LevelToLoad);

};
