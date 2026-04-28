#include "Character/DkPlayerCharacter.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"

ADkPlayerCharacter::ADkPlayerCharacter()
{
	// ------------------------------------------------------------------------
	// Setup the camera boom
	// ------------------------------------------------------------------------

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 800.0f;
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// ------------------------------------------------------------------------
	// Setup the follow camera
	// ------------------------------------------------------------------------

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);

	// ------------------------------------------------------------------------
	// Setup character movement
	// ------------------------------------------------------------------------

	// Don't rotate the character when the controller rotates. Let that just affect the camera.
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true; // Rotate character to moving direction
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 720.0f, 0.0f);
}

void ADkPlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();

	// Set the view target to this character
	APlayerController* OwningPlayerController{ GetController<APlayerController>() };
	if (OwningPlayerController)
	{
		UEnhancedInputLocalPlayerSubsystem* InputSubsystem{
			OwningPlayerController->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()
		};
		if(InputSubsystem)
		{
			InputSubsystem->RemoveMappingContext(GameplayInputMappingContext); // Ensure only one instance of the mapping context
			InputSubsystem->AddMappingContext(GameplayInputMappingContext, 0);
		}
	}
}

void ADkPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent { Cast<UEnhancedInputComponent>(PlayerInputComponent) })
	{
		// Bind the input actions for normal movement
		EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Triggered, this, &ADkPlayerCharacter::Jump);
		EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ADkPlayerCharacter::HandleLookInput);
		EnhancedInputComponent->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ADkPlayerCharacter::HandleMoveInput);

		// Bind the input actions for activating abilities, passing the ability input ID to the handler
		for (const TPair<EDkAbilityInputID, TObjectPtr<UInputAction>>& AbilityInputActionPair : AbilityInputActions)
		{
			if (AbilityInputActionPair.Value)
			{
				EnhancedInputComponent->BindAction(
					AbilityInputActionPair.Value,
					ETriggerEvent::Triggered, 
					this, 
					&ADkPlayerCharacter::HandleAbilityInput, 
					AbilityInputActionPair.Key	// Pass the ability input ID as an additional argument to the handler (variadic)
				);
			}
		}
	}
}

void ADkPlayerCharacter::HandleLookInput(const FInputActionValue& Value)
{
	FVector2D LookAxisVector { Value.Get<FVector2D>() };

	AddControllerPitchInput(-LookAxisVector.Y);
	AddControllerYawInput(LookAxisVector.X);
}

void ADkPlayerCharacter::HandleMoveInput(const FInputActionValue& Value)
{
	FVector2D MoveAxisVector { Value.Get<FVector2D>() };
	MoveAxisVector.Normalize(); // Normalize to prevent faster diagonal movement

	AddMovementInput(GetMoveForwardDirection(), MoveAxisVector.Y);
	AddMovementInput(GetLookRightDirection(), MoveAxisVector.X);
}

void ADkPlayerCharacter::HandleAbilityInput(const FInputActionValue& Value, EDkAbilityInputID AbilityInputID)
{
	bool bPressed{ Value.Get<bool>() };
	if (bPressed)
	{
		GetAbilitySystemComponent()->AbilityLocalInputPressed((int32)AbilityInputID);
	}
	else
	{
		GetAbilitySystemComponent()->AbilityLocalInputReleased((int32)AbilityInputID);
	}

	if (AbilityInputID == EDkAbilityInputID::BasicAttack)
	{
		// Client-side
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			this,
			UDkAbilitySystemStatics::GetBasicAttackInputPressedTag(),
			FGameplayEventData{}
		);

		// Server-side
		ServerSendGameplayEventToSelf(UDkAbilitySystemStatics::GetBasicAttackInputPressedTag(), FGameplayEventData{});
	}
}

void ADkPlayerCharacter::SetInputEnabledForPlayerController(bool bEnabled)
{
	if (APlayerController * PlayerController{ GetController<APlayerController>() })
	{
		if (bEnabled)
		{
			EnableInput(PlayerController);
		}
		else
		{
			DisableInput(PlayerController);
		}
	}
}

void ADkPlayerCharacter::OnDead()
{
	SetInputEnabledForPlayerController(false);
}

void ADkPlayerCharacter::OnRespawned()
{
	SetInputEnabledForPlayerController(true);
}

void ADkPlayerCharacter::OnStunned()
{
	SetInputEnabledForPlayerController(false);
}

void ADkPlayerCharacter::OnUnstunned()
{
	if (!IsDead())
	{
		SetInputEnabledForPlayerController(true);
	}
}

FVector ADkPlayerCharacter::GetLookRightDirection() const
{
	return FollowCamera->GetRightVector();
}

FVector ADkPlayerCharacter::GetLookForwardDirection() const
{
	return FollowCamera->GetForwardVector();
}

FVector ADkPlayerCharacter::GetMoveForwardDirection() const
{
	return FVector::CrossProduct(GetLookRightDirection(), FVector::UpVector);
}
