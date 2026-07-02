#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"

#include "DkGameplayAbility_Dash.generated.h"

class ADkTargetActor_Around;
class UAnimMontage;
class UCharacterMovementComponent;

/**
 * @brief Gameplay Ability that dashes the owner forward, damaging and pushing anyone it passes through.
 *
 * Plays a dash montage, then attaches a detection volume to the owner that continuously reports
 * hostile actors it overlaps while the owner is pushed forward for the duration of the dash.
 */
UCLASS()
class UDkGameplayAbility_Dash : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Overrides the base implementation to define the logic for when the ability ends. */
	virtual void EndAbility(
		const FGameplayAbilitySpecHandle     Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		bool                                 bReplicateEndAbility,
		bool                                 bWasCancelled) override;

	/** @brief Returns the gameplay tag used to trigger the start of the dash from the animation notify. */
	static FGameplayTag GetDashStartEventTag();

private:

	/** @brief Animation montage played while dashing. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* DashMontage;

	/** @brief Gameplay effect class applied to the owner for the duration of the dash. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> DashMovementEffectClass;

	/**
	 * @brief Cached handle for the movement gameplay effect applied to the owner while dashing,
	 * used to remove the effect when the ability ends.
	 */
	FActiveGameplayEffectHandle DashMovementEffectHandle;

	/** @brief Timer handle used to continuously push the owner forward for the duration of the dash. */
	FTimerHandle PushForwardTimerHandle;

	/** @brief Cached movement component of the owner, used to push it forward each tick while dashing. */
	UPROPERTY()
	UCharacterMovementComponent* OwnerCharacterMovementComponent;

	/** @brief Pushes the owner forward for one tick, then schedules itself again for the next tick. */
	void PushForward();

	/** @brief Callback for when the animation notify event for starting the dash is received. */
	UFUNCTION()
	void OnDashStartEventReceived(FGameplayEventData Payload);

	/** @brief Callback for when the detection volume reports a hit target while dashing. Applies damage and a push. */
	UFUNCTION()
	void OnDashTargetReceived(const FGameplayAbilityTargetDataHandle& TargetDataHandle);

// ----------------------------------------------------------------------------
//								Hit Detection
// ----------------------------------------------------------------------------

private:

	/** @brief The target actor class used to continuously detect hostile actors around the owner while dashing. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	TSubclassOf<ADkTargetActor_Around> DetectionTargetClass;

	/** @brief The radius of the detection volume around the owner. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float DetectionRadius{ 300.f };

	/** @brief Name of the socket on the owner actor for the detection volume to attach to. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Targeting")
	FName DetectionAttachmentSocketName{ "DashSocket" };

	/** @brief Gameplay effect class applied to each actor the dash passes through. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> DashHitEffectClass;

	/** @brief The speed at which actors hit by the dash will be pushed away from the owner. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float DashHitPushSpeed{ 3000.f };

};
