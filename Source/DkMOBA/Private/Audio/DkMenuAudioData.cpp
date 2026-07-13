#include "Audio/DkMenuAudioData.h"

const FDkMenuAudioEntry* UDkMenuAudioData::FindEntry(const FGameplayTag& MenuTag) const
{
	return Entries.FindByPredicate([&MenuTag](const FDkMenuAudioEntry& Entry)
	{
		return Entry.MenuTag == MenuTag;
	});
}
