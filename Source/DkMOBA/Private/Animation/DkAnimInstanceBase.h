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

	/** @brief Called when the animation instance is initialized */
	virtual void NativeInitializeAnimation() override;

	/** @brief Called every frame to update the animation */
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	/** 
	 * @brief Called every frame to update the animation in a thread-safe manner
	 * 
	 * Executed on a worker thread, so it should not access any game thread data directly.
	 * Suitable for performing heavy calculations that do not require access to game thread 
	 * data, such as blending or procedural animation.
	 */
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

	/** @brief Getter for the current speed of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetGroundSpeed() const { return GroundSpeed; }

	/** @brief Getter for the current yawning speed of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetYawSpeed() const { return YawSpeed; }

	/** @brief Getter for the current smoothed yawning speed of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetSmoothedYawSpeed() const { return SmoothedYawSpeed; }

	/** @brief Getter for the current look-at rotation yaw offset of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetLookAtRotationYawOffset() const { return LookAtRotationOffset.Yaw; }

	/** @brief Getter for the current look-at rotation pitch offset of the owning player character */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE float GetLookAtRotationPitchOffset() const { return LookAtRotationOffset.Pitch; }

	/** @brief Whether the owning player character is currently moving */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsMoving() const { return GroundSpeed != 0; }

	/** @brief Whether the owning player character is currently idle */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsNotMoving() const { return GroundSpeed == 0; }

	/** @brief Whether the owning player character is currently jumping */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsJumping() const { return bIsJumping; }
	/** @brief Whether the owning player character is currently on the ground */
	UFUNCTION(BlueprintCallable, Category = "Animation", meta = (BlueprintThreadSafe))
	FORCEINLINE bool IsNotJumping() const { return !bIsJumping; }


private:

	/** @brief Cached reference to the owning player character */
	UPROPERTY()
	TObjectPtr<ACharacter> OwnerCharacter;

	/** @brief Cached reference to the owning player character's movement component */
	UPROPERTY()
	TObjectPtr<UCharacterMovementComponent> OwnerPlayerMovementComponent;

	/**
	 * @brief Current ground speed of the owning player character
	 *
	 * Used for locomotion animation blending
	 */
	float GroundSpeed;

	/**
	 * @brief Current yawning speed of the owning player character
	 *
	 * Used for leaning animation blending
	 */
	float YawSpeed;

	/**
	 * @brief Smoothed yawning speed of the owning player character
	 *
	 * Used for leaning animation blending to prevent jittering when the player character is rotating in place
	 */
	float SmoothedYawSpeed;

	/**
	 * @brief Lerp factor for smoothing the yawning speed
	 *
	 * Higher values will result in smoother yawning speed but more delay in response to changes in yawning speed
	 */
	float YawSpeedSmoothingLerpFactor{ 2.f };

	/**
	 * @brief Cached rotation of the owning player character's body from the previous frame
	 *
	 * Used for calculating yawning speed
	 */
	FRotator PreviousBodyRotation;

	/**
	 * @brief Look-at rotation offset between the owning player character's base aim rotation and current body rotation
	 *
	 * Used for calculating the look-at rotation for the head and upper body to make them look in the direction 
	 * of the player's aim, which is then used in Aim Offset animations
	 */
	FRotator LookAtRotationOffset;

	/** @brief Whether the owning player character is currently jumping */
	bool bIsJumping;
};
