#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DkAnimInstanceBase.generated.h"

class ACharacter;
class UCharacterMovementComponent;

/**
 * 
 */
UCLASS()
class UDkAnimInstanceBase : public UAnimInstance
{
	GENERATED_BODY()
	
public:

	/** Called when the animation instance is initialized */
	virtual void NativeInitializeAnimation() override;

	/** Called every frame to update the animation */
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	/** 
	 * Called every frame to update the animation in a thread-safe manner
	 * 
	 * Executed on a worker thread, so it should not access any game thread data directly.
	 * Suitable for performing heavy calculations that do not require access to game thread 
	 * data, such as blending or procedural animation.
	 */
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

	/** Getter for the current speed of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetGroundSpeed() const { return GroundSpeed; }

	/** Getter for the current yawning speed of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetYawSpeed() const { return YawSpeed; }

	/** Getter for the current smoothed yawning speed of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetSmoothedYawSpeed() const { return SmoothedYawSpeed; }

	/** Whether the owning player character is currently moving */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsMoving() const { return GroundSpeed != 0; }

	/** Whether the owning player character is currently idle */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsNotMoving() const { return GroundSpeed == 0; }

	/** Whether the owning player character is currently jumping */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsJumping() const { return bIsJumping; }
	/** Whether the owning player character is currently on the ground */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsNotJumping() const { return !bIsJumping; }


private:

	/** Cached reference to the owning player character */
	UPROPERTY()
	TObjectPtr<ACharacter> OwnerCharacter;
	
	/** Cached reference to the owning player character's movement component */
	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> OwnerPlayerMovementComponent;

	/** 
	 * Current ground speed of the owning player character
	 * 
	 * Used for locomotion animation blending 
	 */
	float GroundSpeed;

	/** 
	 * Current yawning speed of the owning player character
	 *
	 * Used for leaning animation blending 
	 */
	float YawSpeed;

	/** 
	 * Smoothed yawning speed of the owning player character
	 *
	 * Used for leaning animation blending to prevent jittering when the player character is rotating in place
	 */
	float SmoothedYawSpeed;

	/** 
	 * Lerp factor for smoothing the yawning speed
	 *
	 * Higher values will result in smoother yawning speed but more delay in response to changes in yawning speed
	 */
	float YawSpeedSmoothingLerpFactor{ 2.f };

	/** 
	 * Cached rotation of the owning player character's body from the previous frame
	 *
	 * Used for calculating yawning speed 
	 */
	FRotator PreviousBodyRotation;

	/** Whether the owning player character is currently jumping */
	bool bIsJumping;
};
