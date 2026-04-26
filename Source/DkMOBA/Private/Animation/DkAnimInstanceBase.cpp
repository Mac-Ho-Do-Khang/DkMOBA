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
}

void UDkAnimInstanceBase::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
}
