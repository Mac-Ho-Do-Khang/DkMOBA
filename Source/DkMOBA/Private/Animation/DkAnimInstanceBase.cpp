#include "Animation/DkAnimInstanceBase.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UDkAnimInstanceBase::NativeInitializeAnimation()
{
	if (OwnerCharacter = Cast<ACharacter>(TryGetPawnOwner()))
	{
		OwnerPlayerMovementComponent = OwnerCharacter->GetCharacterMovement();
	}
}

void UDkAnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds)
{
	if (!OwnerCharacter || !OwnerPlayerMovementComponent)
	{
		return;
	}

	// Calculate the current ground speed 
	GroundSpeed = OwnerPlayerMovementComponent->Velocity.Length();

	// Calculate the current yaw speed by comparing the current body rotation with the previous body rotation
	FRotator CurrentBodyRotation{ OwnerCharacter->GetActorRotation() };
	FRotator DeltaBodyRotation{ UKismetMathLibrary::NormalizedDeltaRotator(CurrentBodyRotation, PreviousBodyRotation) };
	PreviousBodyRotation = CurrentBodyRotation;
	YawSpeed = DeltaBodyRotation.Yaw / DeltaSeconds;

	// Smooth the yaw speed to prevent jittering
	SmoothedYawSpeed = UKismetMathLibrary::FInterpTo(SmoothedYawSpeed, YawSpeed, DeltaSeconds, YawSpeedSmoothingLerpFactor);

	// Check if the owning player character is currently jumping
	bIsJumping = OwnerPlayerMovementComponent->IsFalling();

	// Calculate the look-at rotation offset by comparing the owning player character's 
	// base aim rotation with the current body rotation
	/// @note APawn::GetBaseAimRotation() only replicates the pitch, not the yaw. Thus, other clients
	/// will not see the correct pitch for the look-at rotation when the owning player character is aiming left or right.
	FRotator BaseAimRotation{ OwnerCharacter->GetBaseAimRotation() };
	LookAtRotationOffset = UKismetMathLibrary::NormalizedDeltaRotator(BaseAimRotation, CurrentBodyRotation);
}

void UDkAnimInstanceBase::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
}
