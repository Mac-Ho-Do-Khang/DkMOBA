// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GAS/DkGameplayAbilityBase.h"
#include "DkGameplayAbility_Shoot.generated.h"

/**
 * 
 */
UCLASS()
class UDkGameplayAbility_Shoot : public UDkGameplayAbilityBase
{
	GENERATED_BODY()

public:

	UDkGameplayAbility_Shoot();

	/** @brief Overrides the base implementation to define the logic for activating this combo ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	virtual void InputReleased(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo) override;

private:

	/** @brief Gets the gameplay tag associated with the projectile spawning event, signaled by the animation notify. */
	static FGameplayTag GetShootingEventTag();

	/** @brief Handler for the gameplay event that signals the start of shooting. */
	UFUNCTION()
	void OnStartShootingEventReceived(FGameplayEventData Payload);

	/** @brief Handler for the gameplay event that signals the stop of shooting. */
	UFUNCTION()
	void OnStopShootingEventReceived(FGameplayEventData Payload);

	/** @brief Handler for the gameplay event that signals the shooting action. */
	UFUNCTION()
	void OnShootingEventReceived(FGameplayEventData Payload);

};
