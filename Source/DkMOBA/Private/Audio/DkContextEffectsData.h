#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"

#include "DkContextEffectsData.generated.h"

class UNiagaraSystem;
class USoundBase;

/**
 * @brief A single motion-effect entry: the sounds and particles to play for a given effect in a given context.
 */
USTRUCT()
struct FDkContextEffect
{
	GENERATED_BODY()

	/** @brief The effect this entry responds to (e.g. a footstep effect). */
	UPROPERTY(EditDefaultsOnly, Category = "Context Effect")
	FGameplayTag EffectTag;

	/**
	 * @brief Context tags that must all be active for this entry to be chosen (e.g. a surface context).
	 *
	 * An empty container matches any context and acts as the fallback; when several entries match, the one
	 * with the most matching context tags wins.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Context Effect")
	FGameplayTagContainer ContextTags;

	/** @brief Sounds to randomly choose from when this entry plays. */
	UPROPERTY(EditDefaultsOnly, Category = "Context Effect")
	TArray<TObjectPtr<USoundBase>> Sounds;

	/** @brief Particle systems to spawn alongside the sound. */
	UPROPERTY(EditDefaultsOnly, Category = "Context Effect")
	TArray<TObjectPtr<UNiagaraSystem>> NiagaraSystems;
};

/**
 * @brief Data-driven library mapping effect tags (plus optional context) to the sounds and particles to play.
 *
 * Assigned per character so different characters can carry different footstep/motion effect sets. Plain
 * data asset (no async loading) to keep configuration simple.
 */
UCLASS()
class UDkContextEffectsData : public UDataAsset
{
	GENERATED_BODY()

public:

	/**
	 * @brief Resolves the best-matching entry for the given effect tag and active contexts.
	 *
	 * Outputs the sounds and particle systems of the most specific entry whose context tags are all present
	 * in the given contexts. Leaves the outputs empty if nothing matches.
	 */
	void GetEffects(
		const FGameplayTag&             EffectTag,
		const FGameplayTagContainer&    Contexts,
		TArray<USoundBase*>&            OutSounds,
		TArray<UNiagaraSystem*>&        OutNiagaraSystems) const;

private:

	/** @brief All motion-effect entries in this library. */
	UPROPERTY(EditDefaultsOnly, Category = "Context Effects")
	TArray<FDkContextEffect> Effects;
};
