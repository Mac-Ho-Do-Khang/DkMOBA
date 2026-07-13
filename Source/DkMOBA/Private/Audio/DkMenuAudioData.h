#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"

#include "DkMenuAudioData.generated.h"

class USoundBase;

/** @brief The category of audio behavior a menu applies to the current background music when it is shown. */
UENUM(BlueprintType)
enum class EDkMenuAudioBehavior : uint8
{
	/** @brief Lowers the volume of whatever is already playing; restored when the menu closes. */
	Duck,
	/** @brief Replaces the current track with a dedicated one for as long as the menu is open. */
	OwnTrack,
	/** @brief Plays a single cue once, without affecting whatever is already playing. */
	OneShotSFX
};

/** @brief Configures how a single menu, identified by its own tag, affects background music when shown and hidden. */
USTRUCT(BlueprintType)
struct FDkMenuAudioEntry
{
	GENERATED_BODY()

	/** @brief Identifies the menu this entry applies to; set as a matching tag property on the menu widget itself. */
	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	FGameplayTag MenuTag;

	/** @brief The audio behavior to apply when the menu is shown. */
	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	EDkMenuAudioBehavior Behavior{ EDkMenuAudioBehavior::Duck };

	/** @brief The track or cue to play; used by the OwnTrack and OneShotSFX behaviors. */
	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	USoundBase* Sound{ nullptr };

	/** @brief For Duck, the target volume as a fraction of normal (0..1). For OwnTrack and OneShotSFX, playback volume. */
	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	float VolumeMultiplier{ 1.f };

	/** @brief Playback pitch; used only by the OneShotSFX behavior. */
	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	float PitchMultiplier{ 1.f };

	/** @brief Fade time in seconds; used by the Duck and OwnTrack behaviors. */
	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	float FadeDuration{ 0.5f };
};

/**
 * @brief Central table of per-menu audio behavior, looked up by each menu's own tag.
 *
 * A single instance is assigned on the game instance. Adding or changing what a menu does to background
 * music is then just editing an entry here; no widget needs its own audio-triggering logic beyond
 * supplying its tag to the music subsystem.
 */
UCLASS()
class UDkMenuAudioData : public UDataAsset
{
	GENERATED_BODY()

public:

	/** @brief Returns the entry configured for the given menu tag, or null if none is configured. */
	const FDkMenuAudioEntry* FindEntry(const FGameplayTag& MenuTag) const;

private:

	UPROPERTY(EditAnywhere, Category = "Menu Audio")
	TArray<FDkMenuAudioEntry> Entries;
};
