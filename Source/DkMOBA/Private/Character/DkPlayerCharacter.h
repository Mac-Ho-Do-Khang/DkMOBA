#pragma once

#include "CoreMinimal.h"
#include "Character/DkCharacterBase.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "InputActionValue.h"

#include "DkPlayerCharacter.generated.h"

class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;

/**
 * 
 */
UCLASS()
class ADkPlayerCharacter : public ADkCharacterBase
{
	GENERATED_BODY()

public:
	/** @brief Default constructor, called when spawned */
	ADkPlayerCharacter();

	/**
	 * @brief Called when the game starts or when spawned
	 *
	 * Binds functionality to input
	 */
	virtual void PawnClientRestart() override;

	/** @brief Called to bind functionality to input */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:

	/** @brief Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** @brief Follow camera */
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** @brief Gets the right direction of the camera's forward vector, used for movement input */
	FVector GetLookRightDirection() const;

	/** @brief Gets the forward direction of the camera's forward vector, used for movement input */
	FVector GetLookForwardDirection() const;

	/**
	 * @brief Gets the forward direction of the camera's forward vector, projected onto the ground
	 * plane, used for movement input
	 */
	FVector GetMoveForwardDirection() const;

// ----------------------------------------------------------------------------
//									Input
// ----------------------------------------------------------------------------

private:

	/** @brief Input action for jumping */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpInputAction;

	/** @brief Input action for looking */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookInputAction;

	/** @brief Input action for moving */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveInputAction;

	/** @brief Input mapping context for gameplay controls */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> GameplayInputMappingContext;

	/** @brief Input actions for activating abilities, mapped by ability input ID */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TMap<EDkAbilityInputID, TObjectPtr<UInputAction>> AbilityInputActions;

	/** @brief Handles input for looking */
	void HandleLookInput(const FInputActionValue& Value);

	/** @brief Handles input for moving */
	void HandleMoveInput(const FInputActionValue& Value);

	/** @brief Handles input for activating abilities */
	void HandleAbilityInput(const FInputActionValue& Value, EDkAbilityInputID AbilityInputID);

	/** @brief Enables or disables player input for this character */
	void SetInputEnabledForPlayerController(bool bEnabled);

// ----------------------------------------------------------------------------
//								Die and Respawn Logic
// ----------------------------------------------------------------------------

private:

	/** @brief Implements custom logic when the character dies */
	virtual void OnDead() override;

	/** @brief Implements custom logic when the character respawns */
	virtual void OnRespawned() override;

// ----------------------------------------------------------------------------
//									Stun Logic
// ----------------------------------------------------------------------------

private:

	/** @brief Implements custom logic when the character gets stunned */
	virtual void OnStunned() override;

	/** @brief Implements custom logic when the character is no longer stunned */
	virtual void OnUnstunned() override;

};
