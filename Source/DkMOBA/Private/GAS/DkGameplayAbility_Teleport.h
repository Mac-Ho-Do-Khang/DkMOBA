#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"

#include "DkGameplayAbility_Teleport.generated.h"

class UAnimMontage;

/**
 * @brief Gameplay Ability that instantly blinks the owner forward, optionally affecting actors along the way.
 *
 * Relocates the owner a fixed distance ahead and can apply one effect to hostile actors and another to
 * friendly actors caught between the start and end positions, either of which may be omitted. The
 * relocation is driven by the authority so movement stays consistent in multiplayer.
 */
UCLASS()
class UDkGameplayAbility_Teleport : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Returns the gameplay tag used to trigger the blink from the animation notify. */
	static FGameplayTag GetTeleportStartEventTag();

private:

	/** @brief Animation montage played when blinking. If unset, the blink happens immediately on activation. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* TeleportMontage;

	/** @brief The forward distance the owner is blinked. */
	UPROPERTY(EditDefaultsOnly, Category = "Teleport")
	float TeleportDistance{ 800.f };

	/** @brief The radius of the swept volume used to gather actors between the start and end positions. */
	UPROPERTY(EditDefaultsOnly, Category = "Teleport")
	float TeleportPathRadius{ 100.f };

	/** @brief Gameplay effect applied to each hostile actor caught along the path. Leave unset to not affect hostiles. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> TeleportHostileEffectClass;

	/** @brief Gameplay effect applied to each friendly actor caught along the path. Leave unset to not affect friendlies. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> TeleportFriendlyEffectClass;

	/** @brief Gameplay cue triggered at the destination when the blink occurs. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	FGameplayTag TeleportGameplayCueTag;

	/** @brief Callback for when the animation notify event for the blink is received. */
	UFUNCTION()
	void OnTeleportStartEventReceived(FGameplayEventData Payload);

	/** @brief Relocates the owner forward and applies effects to any actors caught along the path. */
	void PerformTeleport();

	/** @brief Gathers the actors caught within the swept path between the given start and end positions. */
	void GatherActorsAlongPath(const FVector& PathStart, const FVector& PathEnd, TArray<AActor*>& OutActors) const;

};
