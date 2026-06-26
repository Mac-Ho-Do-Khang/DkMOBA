// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"
#include "DkGameplayAbility_Shoot.generated.h"

class ADkProjectileActor;
class UAnimMontage;

/**
 * @brief Gameplay Ability that spawns and fires a projectile from the owning character.
 *
 * Plays a shooting montage, listens for animation-notify events to spawn the
 * `ADkProjectileActor`, and ends gracefully when the input is released.
 */
UCLASS()
class UDkGameplayAbility_Shoot : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_Shoot();

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Overrides the base implementation to stop shooting when the input is released. */
	virtual void InputReleased(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo) override;

	/** @brief Overrides the base implementation to clean up the shooting montage and aim timer when the ability ends. */
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool                                 bReplicateEndAbility,
		bool                                 bWasCancelled) override;

private:

	/** @brief Gets the gameplay tag associated with the projectile spawning event, signaled by the animation notify. */
	static FGameplayTag GetShootingEventTag();

	/** @brief The projectile class to spawn when the shooting event is received. */
	UPROPERTY(EditDefaultsOnly, Category = "Shooting")
	TSubclassOf<ADkProjectileActor> ProjectileClass;

	/** @brief The speed at which the projectile will travel. */
	UPROPERTY(EditDefaultsOnly, Category = "Shooting")
	float ShootProjectileSpeed{ 2000.f };

	/** @brief The maximum range the projectile can travel before being destroyed. */
	UPROPERTY(EditDefaultsOnly, Category = "Shooting")
	float ShootProjectileMaxRange{ 2000.f };

	/** @brief The gameplay effect to apply on hit. */
	UPROPERTY(EditDefaultsOnly, Category = "Shooting")
	TSubclassOf<UGameplayEffect> ShootProjectileHitEffectClass;

	/** @brief Animation montage played while the shooting ability is active. */
	UPROPERTY(EditDefaultsOnly, Category = "Montage")
	UAnimMontage* ShootingMontage;

	/** @brief Handler for the gameplay event that signals the start of shooting. */
	UFUNCTION()
	void OnStartShootingEventReceived(FGameplayEventData Payload);

	/** @brief Handler for the gameplay event that signals the stop of shooting. */
	UFUNCTION()
	void OnStopShootingEventReceived(FGameplayEventData Payload);

	/** @brief Handler for the gameplay event that signals the shooting action. */
	UFUNCTION()
	void OnShootingEventReceived(FGameplayEventData Payload);

	/** @brief Returns the currently aimed target actor if it is still valid for shooting, otherwise returns nullptr. */
	AActor* GetAimTargetActorIfValid() const;

// ----------------------------------------------------------------------------
//								Target Locking
// ----------------------------------------------------------------------------

	/** @brief The actor that the owning actor is currently aiming at. */
	UPROPERTY()
	AActor* AimedTargetActor;

	/** @brief The ability system component of the currently aimed target actor, cached for quick access. */
	UPROPERTY()
	UAbilitySystemComponent* AimedTargetAbilitySystemComponent;

	/** @brief Timer handle for updating the aimed target actor. */
	FTimerHandle AimTargetUpdateTimerHandle;

	/** @brief Finds the actor that the owning actor is currently aiming at and updates the aimed target actor. */
	void FindAimTargetActor();

	/** @brief The interval at which the aimed target actor should be updated while the ability is active. */
	UPROPERTY(EditDefaultsOnly, Category = "Target Locking")
	float AimTargetUpdateInterval{ 0.1f };

	/** @brief Starts a timer to periodically update the aimed target actor while the ability is active. */
	void StartAimTargetUpdateTimer();

	/** @brief Stops the timer that updates the aimed target actor. */
	void StopAimTargetUpdateTimer();

	/** @brief Checks if the currently aimed target actor is valid for shooting. */
	bool HasValidAimedTarget() const;

	/** @brief Checks if the currently aimed target actor is within the shooting range. */
	bool IsAimedTargetInRange() const;

	/** @brief Callback for when the currently aimed target actor dies. */
	void OnAimedTargetDied(const FGameplayTag CallbackTag, int32 NewCount);

};
