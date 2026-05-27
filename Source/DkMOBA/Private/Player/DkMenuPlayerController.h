#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DkMenuPlayerController.generated.h"

class UUserWidget;

/**
 * @brief Base menu player controller that owns and spawns the menu root widget.
 */
UCLASS()
class ADkMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:

	/** @brief Called when the game starts or when spawned */
	virtual void BeginPlay() override;
	
	/** @brief Called when the PlayerState is replicated */
	virtual void OnRep_PlayerState() override;

private:

	/** @brief The class of the menu widget to spawn */
	UPROPERTY(EditDefaultsOnly, Category = "Menu")
	TSubclassOf<UUserWidget> MenuWidgetClass;

	/** @brief The instance of the menu widget */
	UPROPERTY()
	class UUserWidget* MenuWidget;

	/** @brief Spawns the menu widget and adds it to the viewport */
	void SpawnMenuWidget();

};
