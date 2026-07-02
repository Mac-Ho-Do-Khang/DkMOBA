#pragma once

#include "CoreMinimal.h"
#include "Abilities/Tasks/AbilityTask.h"
#include "AttributeSet.h"
#include "GameplayEffectTypes.h"

#include "DkAbilityTask_ChannelResource.generated.h"

class UAbilitySystemComponent;
class UGameplayEffect;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDkChannelResourceDepletedDelegate);

/**
 * @brief Ability task that continuously drains a resource for as long as it runs and reports when it is depleted.
 *
 * Applies a consumption gameplay effect to the owning actor and watches a resource attribute; once the
 * attribute can no longer sustain the consumption effect, it broadcasts a depletion event so the owning
 * ability can end. Draining and monitoring run on the authority only, and the consumption effect is
 * automatically removed (and the attribute watch released) when the task ends. Lets any ability compose
 * a continuous resource-draining channel without duplicating the drain/monitor/cleanup logic.
 */
UCLASS()
class UDkAbilityTask_ChannelResource : public UAbilityTask
{
	GENERATED_BODY()

public:

	/** @brief Broadcast when the watched resource can no longer sustain the consumption effect. */
	UPROPERTY(BlueprintAssignable)
	FDkChannelResourceDepletedDelegate OnResourceDepleted;

	/**
	 * @brief Creates a task that drains the given consumption effect from the owner while watching the given
	 * resource attribute, broadcasting once the resource can no longer sustain the effect.
	 */
	static UDkAbilityTask_ChannelResource* ChannelResource(
		UGameplayAbility*            OwningAbility,
		TSubclassOf<UGameplayEffect> ConsumptionEffectClass,
		FGameplayAttribute           ResourceAttribute);

	/** @brief Applies the consumption effect and begins watching the resource attribute on the authority. */
	virtual void Activate() override;

protected:

	/** @brief Removes the consumption effect and stops watching the resource attribute. */
	virtual void OnDestroy(bool bInOwnerFinished) override;

private:

	/** @brief The gameplay effect applied to the owner to continuously consume the resource. */
	UPROPERTY()
	TSubclassOf<UGameplayEffect> ConsumptionEffectClass;

	/** @brief The attribute whose changes are watched to detect resource depletion. */
	FGameplayAttribute ResourceAttribute;

	/** @brief Cached ability system component the task runs on, used to apply/remove the effect and watch the attribute. */
	UPROPERTY()
	UAbilitySystemComponent* CachedAbilitySystemComponent;

	/** @brief Handle to the applied consumption effect, used to remove it when the task ends. */
	FActiveGameplayEffectHandle ConsumptionEffectHandle;

	/** @brief Callback for when the watched attribute changes; broadcasts depletion once the effect can no longer be sustained. */
	void OnResourceAttributeChanged(const FOnAttributeChangeData& Data);

};
