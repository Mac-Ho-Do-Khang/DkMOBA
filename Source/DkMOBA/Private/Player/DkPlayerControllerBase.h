#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DkPlayerControllerBase.generated.h"

class ADkPlayerCharacter;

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

	/** @brief Cached reference to the player character possessed by this controller */
	UPROPERTY()
	TObjectPtr<ADkPlayerCharacter> DkPlayerCharacter;

};
