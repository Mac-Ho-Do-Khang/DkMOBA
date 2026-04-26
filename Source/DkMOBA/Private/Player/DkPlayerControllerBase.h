#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DkPlayerControllerBase.generated.h"

class ADkPlayerCharacter;
class UDkGameplayWidget;

/**
 * 
 */
UCLASS()
class ADkPlayerControllerBase : public APlayerController
{
	GENERATED_BODY()
	
public:

	/** @brief Called server-side only, when the controller possesses a new pawn */
	void OnPossess(APawn* InPawn) override;

	/** @brief Called server-side only, when the controller unpossesses its current pawn */
	void AcknowledgePossession(APawn* NewPawn) override;

private:

	/** 
	 * @brief Spawns the gameplay widget and adds it to the viewport
	 * 
	 * Called client-side only as server is only responsible for gameplay logic and state.
	 */
	void SpawnGameplayWidget();

	/** @brief Cached reference to the player character possessed by this controller */
	UPROPERTY()
	TObjectPtr<ADkPlayerCharacter> DkPlayerCharacter;

	/** @brief Cached reference to the gameplay widget class owned by this controller */
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UDkGameplayWidget> GameplayWidgetClass;

	/** @brief Cached reference to the gameplay widget instance owned by this controller */
	UPROPERTY()
	TObjectPtr<UDkGameplayWidget> GameplayWidget;

};
