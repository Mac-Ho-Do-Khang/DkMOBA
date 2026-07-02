#pragma once

#include "CoreMinimal.h"
#include "GAS/DkBaseGameplayAbility.h"

#include "DkGameplayAbility_Tornado.generated.h"

class UAnimMontage;

/**
 * @brief Gameplay Ability that spins the owner in place, damaging and pushing away anyone caught in range.
 *
 * Plays a looping spin montage and reacts to damage events sent by animation notifies during the
 * spin, applying a hit effect and push to whichever targets each notify reports. Ends when the
 * player releases the ability, the montage finishes, or the configured duration elapses.
 */
UCLASS()
class UDkGameplayAbility_Tornado : public UDkBaseGameplayAbility
{
	GENERATED_BODY()

public:

	/** @brief Overrides the base implementation to define the logic for activating this ability. */
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle	 Handle,
		const FGameplayAbilityActorInfo*     ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData*            TriggerEventData) override;

	/** @brief Returns the gameplay tag used to trigger a damage tick from the animation notify. */
	static FGameplayTag GetTornadoDamageEventTag();

private:

	/** @brief Animation montage played while spinning. */
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* TornadoMontage;

	/** @brief The maximum duration, in seconds, the ability can be held for before it automatically ends. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float TornadoDuration{ 4.f };

	/** @brief Gameplay effect class applied to each target reported by a damage event. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<UGameplayEffect> TornadoHitEffectClass;

	/** @brief The speed at which targets hit while spinning will be pushed away from the owner. */
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float TornadoHitPushSpeed{ 3000.f };

	/** @brief Callback for when the animation notify event for a damage tick is received. */
	UFUNCTION()
	void OnTornadoDamageEventReceived(FGameplayEventData Payload);

};
