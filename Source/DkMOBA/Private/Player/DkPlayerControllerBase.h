#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GenericTeamAgentInterface.h"
#include "DkPlayerControllerBase.generated.h"

class ADkPlayerCharacter;
class UDkGameplayWidget;
class UInputAction;
class UInputMappingContext;

/**
 * 
 */
UCLASS()
class ADkPlayerControllerBase : public APlayerController, public IGenericTeamAgentInterface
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

// ----------------------------------------------------------------------------
//								Team-based Logic
// ----------------------------------------------------------------------------

public:
	/** @brief Returns the team ID of this controller for AI perception and team-based logic */
	virtual FGenericTeamId GetGenericTeamId() const override;

	/** @brief Sets the team ID of this controller for AI perception and team-based logic */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;

	/** @brief Replicates properties to clients */
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:

	/** @brief The team ID of this controller for AI perception and team-based logic */
	UPROPERTY(Replicated)
	FGenericTeamId TeamID{};

// ----------------------------------------------------------------------------
//									Input
// ----------------------------------------------------------------------------

public:

	/** @brief Sets up input bindings for this controller */
	virtual void SetupInputComponent() override;

private:

	/** @brief Cached reference to the input mapping context for UI interactions */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> UIInputMappingContext;

	/** @brief Cached reference to the input action for toggling the shop widget */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ShopWidgetToggleInputAction;

	/** @brief Handler for toggling the shop widget when the corresponding input action is triggered */
	UFUNCTION()
	void ToggleShopWidget();

};
