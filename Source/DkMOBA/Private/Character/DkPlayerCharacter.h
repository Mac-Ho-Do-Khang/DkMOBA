#pragma once

#include "CoreMinimal.h"
#include "Character/DkCharacterBase.h"
#include "GAS/DkGameplayAbilityTypes.h"
#include "InputActionValue.h"

#include "DkPlayerCharacter.generated.h"

class UCameraComponent;
class UDkPlayerAttributeSet;
class UDkInventoryComponent;
class UInputAction;
class UInputMappingContext;
class USpringArmComponent;

/**
 * @brief Playable character class controlled by a human player.
 *
 * Extends `ADkCharacterBase` with a spring-arm camera, Enhanced Input bindings,
 * a player-specific Attribute Set, and an Inventory Component. Overrides the eye
 * view point to use the camera's position for accurate aiming and targeting.
 */
UCLASS()
class ADkPlayerCharacter : public ADkCharacterBase
{
	GENERATED_BODY()

public:

	ADkPlayerCharacter();

	/**
	 * @brief Called when the game starts or when spawned
	 *
	 * Binds functionality to input
	 */
	virtual void PawnClientRestart() override;

	/** 
	 * @brief Gets the location and rotation based on the camera's position and orientation instead of the character's, 
	 * so that aiming and targeting can be based on the camera's view 
	 */
	virtual void GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const override;

private:

	UPROPERTY()
	UDkPlayerAttributeSet* PlayerAttributeSet;

	/** @brief Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	USpringArmComponent* CameraBoom;

	/** @brief Follow camera */
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	UCameraComponent* FollowCamera;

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
//							Gameplay Ability System
// ----------------------------------------------------------------------------

private:

	/** @brief Called when the character's aiming status changes (e.g., when they start or stop aiming) */
	virtual void OnCharacterAimingStatusChanged(bool bIsAiming) override;

// ----------------------------------------------------------------------------
//									Input
// ----------------------------------------------------------------------------

private:

	/** @brief Input action for jumping */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* JumpInputAction;

	/** @brief Input action for looking */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* LookInputAction;

	/** @brief Input action for moving */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* MoveInputAction;

	/** @brief Chorded input action for learning an ability */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* AbilityLearnChordedAction;
	/** @brief Input action for using inventory an item */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* UseInventoryAction;

	/** @brief Input mapping context for gameplay controls */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* GameplayInputMappingContext;

	/** @brief Input actions for activating abilities, mapped by ability input ID */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TMap<EDkAbilityInputID, UInputAction*> AbilityInputActions;

	/** @brief Called to bind functionality to input */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** @brief Enables or disables player input for this character */
	void SetInputEnabledForPlayerController(bool bEnabled);

	/** @brief Handles input for looking */
	void HandleLookInput(const FInputActionValue& Value);

	/** @brief Handles input for moving */
	void HandleMoveInput(const FInputActionValue& Value);

	/** @brief Handles input for activating abilities */
	void HandleAbilityInput(const FInputActionValue& Value, EDkAbilityInputID AbilityInputID);

	/** @brief Handles input for the ability learn chorded action when the input is pressed */
	void HandleAbilityLearnChordedInputDown(const FInputActionValue& Value);

	/** @brief Handles input for the ability learn chorded action when the input is released */
	void HandleAbilityLearnChordedInputUp(const FInputActionValue& Value);

	/** @brief Handles input for using an inventory item */
	void HandleUseInventoryInput(const FInputActionValue& Value);

	/** @brief Whether the ability learn chorded input is currently held down */
	bool bAbilityLearnChordedInputDown{ false };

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

// ----------------------------------------------------------------------------
//								Camera View Logic
// ----------------------------------------------------------------------------

private:

	/** @brief The local offset to apply to the camera when the character is aiming, relative to the camera boom's socket location */
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	FVector CameraAimLocalOffset;

	/** @brief The speed at which the camera will lerp to the target local offset when the character starts or stops aiming */
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float CameraLerpSpeed{ 15.f };

	/** @brief Timer handle for managing the camera local offset lerp */
	FTimerHandle CameraLerpTimerHandle;

	/** @brief Lerps the camera to the target local offset over time */
	void LerpCameraToLocalOffset(const FVector& TargetLocalOffset);

	/** @brief Tick function for lerping the camera to the target local offset */
	void LerpCameraToLocalOffsetTick(FVector TargetLocalOffset);

// ----------------------------------------------------------------------------
//									Inventory
// ----------------------------------------------------------------------------

private:

	/** @brief The inventory component of this character, used to manage purchases and gold */
	UDkInventoryComponent* InventoryComponent;

};
