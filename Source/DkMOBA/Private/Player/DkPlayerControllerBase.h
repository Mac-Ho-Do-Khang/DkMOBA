#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GenericTeamAgentInterface.h"
#include "DkPlayerControllerBase.generated.h"

class ADkPlayerCharacter;
class UDkGameplayWidget;
class UInputAction;
class UInputMappingContext;
enum class EDkGameplayMenuReason : uint8;

/**
 * @brief Base player controller that manages team assignment, input setup, and the gameplay HUD widget.
 *
 * Spawns the gameplay widget client-side upon possession, implements
 * `IGenericTeamAgentInterface` for AI perception, and sets up input bindings
 * for shop and menu toggling.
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
	ADkPlayerCharacter* DkPlayerCharacter;

	/** @brief Cached reference to the gameplay widget class owned by this controller */
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UDkGameplayWidget> GameplayWidgetClass;

	/** @brief Cached reference to the gameplay widget instance owned by this controller */
	UPROPERTY()
	UDkGameplayWidget* GameplayWidget;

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
	UInputMappingContext* UIInputMappingContext;

	/** @brief Cached reference to the input action for toggling the shop widget */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* ShopWidgetToggleInputAction;

	/** @brief Cached reference to the input action for toggling the gameplay menu widget */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* GameplayMenuToggleInputAction;

	/** @brief Handler for toggling the shop widget when the corresponding input action is triggered */
	UFUNCTION()
	void ToggleShopWidget();

	/** @brief Handler for toggling the gameplay menu widget when the corresponding input action is triggered */
	UFUNCTION()
	void ToggleGameplayMenuWidget();

// ----------------------------------------------------------------------------
//									Game Flow
// ----------------------------------------------------------------------------

public:

	/** @brief Handler for when the match finishes, called server-side only by the game mode */
	void OnMatchFinished(AActor* FocusedTarget, int WinningTeamId);

private:

	/** @brief The time it takes for the camera to blend to the match finish view when the match ends */
	UPROPERTY(EditDefaultsOnly, Category = "View")
	float MatchFinishCameraBlendTime{ 1.5f };

	/** @brief The delay (in seconds) after the camera blend before the match result screen is shown. */
	UPROPERTY(EditDefaultsOnly, Category = "View")
	float MatchResultDisplayDelay{ 3.5f };

	/** @brief Client-side handler for when the match finishes, called by the server via RPC */
	UFUNCTION(Client, Reliable)
	void Client_MatchFinished(AActor* FocusedTarget, int WinningTeamId);

	/** @brief Displays the match result (victory or defeat) on the gameplay widget. */
	void ShowMatchResult();

	/** @brief The menu reason (victory or defeat) to show once the post-match camera blend delay elapses. */
	EDkGameplayMenuReason PendingMenuReason{};

};
