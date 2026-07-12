#include "Audio/DkMusicSubsystem.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"

UDkMusicSubsystem* UDkMusicSubsystem::Get(const UObject* WorldContextObject)
{
	if (UGameInstance* GameInstance{ UGameplayStatics::GetGameInstance(WorldContextObject) })
	{
		return GameInstance->GetSubsystem<UDkMusicSubsystem>();
	}

	return nullptr;
}

void UDkMusicSubsystem::PlayMusic(USoundBase* Music, float FadeDuration, float VolumeMultiplier)
{
	if (!Music || Music == CurrentMusic)
	{
		return;
	}

	UWorld* World{ GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr };
	if (!World)
	{
		return;
	}

	// Fade out any track already playing before swapping in the new one.
	if (MusicComponent)
	{
		MusicComponent->FadeOut(FadeDuration, 0.f);
		MusicComponent = nullptr;
	}

	// Persist across level transitions so music continues seamlessly through loads; don't auto-destroy so we
	// keep a handle to fade it out later. Returns null on a dedicated server (no audio device), which is fine.
	MusicComponent = UGameplayStatics::CreateSound2D(
		World, Music, VolumeMultiplier, 1.f, 0.f, nullptr,
		/*bPersistAcrossLevelTransition*/ true, /*bAutoDestroy*/ false
	);

	if (MusicComponent)
	{
		CurrentMusic = Music;
		MusicComponent->FadeIn(FadeDuration, VolumeMultiplier);
	}
}

void UDkMusicSubsystem::StopMusic(float FadeDuration)
{
	if (MusicComponent)
	{
		MusicComponent->FadeOut(FadeDuration, 0.f);
		MusicComponent = nullptr;
	}
	CurrentMusic = nullptr;
}

void UDkMusicSubsystem::DuckMusic(float VolumeMultiplier, float FadeDuration)
{
	if (MusicComponent)
	{
		MusicComponent->AdjustVolume(FadeDuration, VolumeMultiplier);
	}
}

void UDkMusicSubsystem::RestoreMusic(float FadeDuration)
{
	if (MusicComponent)
	{
		MusicComponent->AdjustVolume(FadeDuration, 1.f);
	}
}

void UDkMusicSubsystem::Deinitialize()
{
	if (MusicComponent)
	{
		MusicComponent->Stop();
		MusicComponent = nullptr;
	}
	CurrentMusic = nullptr;

	Super::Deinitialize();
}
