#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "DkMusicSubsystem.generated.h"

class UAudioComponent;
class UDkMenuAudioData;
class USoundBase;

/**
 * @brief Manages a single background music track that persists across level transitions (menu -> lobby -> game).
 *
 * Lives on the game instance so it survives level travel. Music is a purely client-side, 2D presentation
 * concern, so it is not networked. Call from menu/level scripts to swap or stop the track with a fade.
 */
UCLASS()
class UDkMusicSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	/** @brief Convenience accessor: returns the music subsystem for the given world context, or null if unavailable. */
	static UDkMusicSubsystem* Get(const UObject* WorldContextObject);

	/**
	 * @brief Fades in the given track, fading out and replacing any track currently playing.
	 *
	 * Does nothing if the requested track is already the current one (so re-requesting the same track,
	 * e.g. across the main-menu -> lobby widget swap on a shared level, plays it continuously). Passing
	 * null is a no-op. The sound asset itself should be authored to loop.
	 */
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void PlayMusic(USoundBase* Music, float FadeDuration = 1.f, float VolumeMultiplier = 1.f);

	/** @brief Fades out and stops the current track. */
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void StopMusic(float FadeDuration = 1.f);

	/**
	 * @brief Fades the current track down to a fraction of its volume (e.g. while a menu is open),
	 * without stopping it. Call RestoreMusic to bring it back.
	 *
	 * @param VolumeMultiplier The target volume as a fraction of the track's normal volume (0..1).
	 * @param FadeDuration     How long the fade takes, in seconds.
	 */
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void DuckMusic(float VolumeMultiplier = 0.3f, float FadeDuration = 0.5f);

	/** @brief Fades the current track back up to its normal volume after a DuckMusic call. */
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void RestoreMusic(float FadeDuration = 0.5f);

	/**
	 * @brief Applies the audio behavior configured for the given menu tag (duck the current track, play a
	 * dedicated one, or play a one-shot cue), looked up from the game instance's menu audio table.
	 *
	 * Does nothing if the tag has no configured entry.
	 */
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void ApplyMenuAudio(FGameplayTag MenuTag);

	/** @brief Reverts the audio behavior applied by a prior ApplyMenuAudio call for the given menu tag. */
	UFUNCTION(BlueprintCallable, Category = "Audio")
	void RevertMenuAudio(FGameplayTag MenuTag);

	virtual void Deinitialize() override;

private:

	/** @brief Returns the game instance's menu audio table, or null if unavailable. */
	UDkMenuAudioData* GetMenuAudioData() const;

	/** @brief The audio component playing the current track, if any. */
	UPROPERTY()
	TObjectPtr<UAudioComponent> MusicComponent;

	/** @brief The track currently playing, used to avoid restarting the same music. */
	UPROPERTY()
	TObjectPtr<USoundBase> CurrentMusic;

	/** @brief The track that was playing before an OwnTrack menu was applied, restored when that menu is reverted. */
	UPROPERTY()
	TObjectPtr<USoundBase> PreMenuMusic;
};
