// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/DkCharacterBase.h"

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
	/** Default constructor, called when spawned */
	ADkPlayerCharacter();

	/** 
	 * Called when the game starts or when spawned
	 *
	 * Binds functionality to input 
	 */
	virtual void PawnClientRestart() override;

	/** Called to bind functionality to input */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleDefaultsOnly, Category = "View")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** Input action for jumping */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpInputAction;

	/** Input action for looking */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookInputAction;
	
	/** Input action for moving */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveInputAction;

	/** Input mapping context for gameplay controls */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> GameplayInputMappingContext;

	/** Handles input for looking */
	void HandleLookInput(const FInputActionValue& Value);

	/** Handles input for moving */
	void HandleMoveInput(const FInputActionValue& Value);
	
	/** Gets the right direction of the camera's forward vector, used for movement input */
	FVector GetLookRightDirection() const;

	/** Gets the forward direction of the camera's forward vector, used for movement input */
	FVector GetLookForwardDirection() const;

	/** 
	 * Gets the forward direction of the camera's forward vector, projected onto the ground 
	 * plane, used for movement input 
	 */
	FVector GetMoveForwardDirection() const;
};
