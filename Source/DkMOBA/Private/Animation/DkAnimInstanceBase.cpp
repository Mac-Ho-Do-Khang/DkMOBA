#include "Animation/DkAnimInstanceBase.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "Kismet/KismetMathLibrary.h"

void UDkAnimInstanceBase::NativeInitializeAnimation()
{
	OwnerCharacter = Cast<ACharacter>(TryGetPawnOwner());
	if (OwnerCharacter)
	{
		OwnerPlayerMovementComponent = OwnerCharacter->GetCharacterMovement();
	}

	UAbilitySystemComponent* OwnerASC{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TryGetPawnOwner()) };
	if (OwnerASC)
	{
		OwnerASC->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusAimingTag())
			.AddUObject(this, &UDkAnimInstanceBase::OnOwnerAimingStatusUpdated);
	}
}

void UDkAnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds)
{
	if (!OwnerCharacter || !OwnerPlayerMovementComponent)
	{
		return;
	}

	// Calculate the current yaw speed by comparing the current body rotation with the previous body rotation
	FRotator CurrentBodyRotation{ OwnerCharacter->GetActorRotation() };
	FRotator DeltaBodyRotation{ UKismetMathLibrary::NormalizedDeltaRotator(CurrentBodyRotation, PreviousBodyRotation) };
	PreviousBodyRotation = CurrentBodyRotation;
	YawSpeed = DeltaBodyRotation.Yaw / DeltaSeconds;

	// Smooth the yaw speed to prevent jittering
	SmoothedYawSpeed = UKismetMathLibrary::FInterpTo(
		SmoothedYawSpeed, YawSpeed, DeltaSeconds, YawSpeed == 0 ? YawSpeedToZeroSmoothingLerpFactor : YawSpeedSmoothingLerpFactor
	);

	// Check if the owning player character is currently jumping
	bIsJumping = OwnerPlayerMovementComponent->IsFalling();

	// Calculate the look-at rotation offset by comparing the owning player character's 
	// base aim rotation with the current body rotation
	/// @bug APawn::GetBaseAimRotation() only replicates the pitch, not the yaw. Thus, other clients
	/// will not see the correct pitch for the look-at rotation when the owning player character is aiming left or right.
	FRotator ControlRotation{ OwnerCharacter->GetBaseAimRotation() };
	LookAtRotationOffset = UKismetMathLibrary::NormalizedDeltaRotator(ControlRotation, CurrentBodyRotation);

	// Calculate the current speeds
	FVector Velocity{ OwnerPlayerMovementComponent->Velocity };
	GroundSpeed = Velocity.Length();
	ForwardSpeed = Velocity.Dot(ControlRotation.Vector());
	RightSpeed = Velocity.Dot(ControlRotation.Vector().Cross(FVector::DownVector));
}

void UDkAnimInstanceBase::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
}

bool UDkAnimInstanceBase::ShouldDoFullBodyAnimation() const
{
	return GroundSpeed <= 0.f && !bIsAiming;
}

void UDkAnimInstanceBase::OnOwnerAimingStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	bIsAiming = NewCount != 0;
}
