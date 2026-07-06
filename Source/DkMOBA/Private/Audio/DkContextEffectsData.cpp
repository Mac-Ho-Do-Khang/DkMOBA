#include "Audio/DkContextEffectsData.h"

void UDkContextEffectsData::GetEffects(
	const FGameplayTag&          EffectTag,
	const FGameplayTagContainer& Contexts,
	TArray<USoundBase*>&         OutSounds,
	TArray<UNiagaraSystem*>&     OutNiagaraSystems) const
{
	const FDkContextEffect* BestEntry{ nullptr };
	int32 BestSpecificity{ -1 };

	for (const FDkContextEffect& Entry : Effects)
	{
		if (Entry.EffectTag != EffectTag)
		{
			continue;
		}

		// The entry qualifies only if every context tag it requires is currently active. An empty
		// requirement is a subset of any context, so it always qualifies as the fallback.
		if (!Contexts.HasAll(Entry.ContextTags))
		{
			continue;
		}

		// Prefer the most specific qualifying entry (the one requiring the most context tags).
		const int32 Specificity{ Entry.ContextTags.Num() };
		if (Specificity > BestSpecificity)
		{
			BestSpecificity = Specificity;
			BestEntry = &Entry;
		}
	}

	if (!BestEntry)
	{
		return;
	}

	for (const TObjectPtr<USoundBase>& Sound : BestEntry->Sounds)
	{
		if (Sound)
		{
			OutSounds.Add(Sound);
		}
	}

	for (const TObjectPtr<UNiagaraSystem>& NiagaraSystem : BestEntry->NiagaraSystems)
	{
		if (NiagaraSystem)
		{
			OutNiagaraSystems.Add(NiagaraSystem);
		}
	}
}
