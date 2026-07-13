#include "Widgets/DkGameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Audio/DkMusicSubsystem.h"
#include "Components/CanvasPanel.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/GameInstance.h"
#include "GAS/DkAbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "Widgets/DkAbilityListView.h"
#include "Widgets/DkGameplayMenuWidget.h"
#include "Widgets/DkShopWidget.h"
#include "Widgets/DkValueGaugeWidget.h"

void UDkGameplayWidget::NativeConstruct()
{
	Super::NativePreConstruct();

	OwnerAbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());

	if (OwnerAbilitySystemComponent)
	{
		// Bind the health gauge to health-related attributes
		HealthGauge->SetValueAndBindToGameplayAttribute(
			OwnerAbilitySystemComponent,
			FGameplayAttribute(UDkAttributeSet::GetHealthAttribute()),
			FGameplayAttribute(UDkAttributeSet::GetMaxHealthAttribute())
		);

		// Bind the mana gauge to mana-related attributes
		ManaGauge->SetValueAndBindToGameplayAttribute(
			OwnerAbilitySystemComponent,
			FGameplayAttribute(UDkAttributeSet::GetManaAttribute()),
			FGameplayAttribute(UDkAttributeSet::GetMaxManaAttribute())
		);
	}

	SetMouseCursorVisibility(false);
	FocusInputToGameOnly();

	if (GameplayMenuWidget)
	{
		GameplayMenuWidget->GetOnResumeButtonClickedEventDelegate().AddDynamic(this, &UDkGameplayWidget::ToggleGameplayMenuWidget);
	}

	// Start the in-match music; the pause menu ducks this track and win/lose replaces it.
	if (UDkMusicSubsystem* MusicSubsystem{ GetMusicSubsystem() })
	{
		MusicSubsystem->ApplyMenuAudio(GameMenuAudioTag);
	}
}

void UDkGameplayWidget::ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> AbilitiesBindings)
{
	AbilityListView->ConfigureAbilitiesDisplay(AbilitiesBindings);
}

void UDkGameplayWidget::ToggleShopWidget()
{
	if (ShopWidget->GetVisibility() == ESlateVisibility::HitTestInvisible)
	{
		ShopWidget->SetVisibility(ESlateVisibility::Visible);
		PlayShopWidgetPopUpAnimation(true);
		SetOwningPawnInputEnabled(false);
		SetMouseCursorVisibility(true);
		FocusInputToGameAndUI();
		ShopWidget->SetFocus();

		if (UDkMusicSubsystem* MusicSubsystem{ GetMusicSubsystem() })
		{
			MusicSubsystem->ApplyMenuAudio(ShopMenuAudioTag);
		}
	}
	else
	{
		ShopWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
		PlayShopWidgetPopUpAnimation(false);
		SetOwningPawnInputEnabled(true);
		SetMouseCursorVisibility(false);
		FocusInputToGameOnly();
	}
}

void UDkGameplayWidget::ToggleGameplayMenuWidget()
{
	if (MainWidgetSwitcher->GetActiveWidget() == GameplayMenuWidgetRootPanel)
	{
		// Resuming from pause: revert the ducked gameplay music and hand input back to the game.
		ExitGameplayMenuState();

		if (UDkMusicSubsystem* MusicSubsystem{ GetMusicSubsystem() })
		{
			MusicSubsystem->RevertMenuAudio(PauseMenuAudioTag);
		}
	}
	else
	{
		ShowGameplayMenu(EDkGameplayMenuReason::Pause);
	}
}

void UDkGameplayWidget::ShowGameplayMenu(EDkGameplayMenuReason Reason)
{
	if (GameplayMenuWidget)
	{
		GameplayMenuWidget->SetMenuTitleText(GetMenuTitleForReason(Reason));

		// Resuming only makes sense for a pause; the win/lose end screen has no game to return to.
		GameplayMenuWidget->SetResumeButtonVisibility(Reason == EDkGameplayMenuReason::Pause);
	}

	ApplyMenuAudio(Reason);
	EnterGameplayMenuState();
}

void UDkGameplayWidget::EnterGameplayMenuState()
{
	MainWidgetSwitcher->SetActiveWidget(GameplayMenuWidgetRootPanel);
	SetOwningPawnInputEnabled(false);
	SetMouseCursorVisibility(true);
	FocusInputToGameAndUI();
}

void UDkGameplayWidget::ExitGameplayMenuState()
{
	MainWidgetSwitcher->SetActiveWidget(GameplayWidgetRootPanel);
	SetOwningPawnInputEnabled(true);
	SetMouseCursorVisibility(false);
	FocusInputToGameOnly();
}

FString UDkGameplayWidget::GetMenuTitleForReason(EDkGameplayMenuReason Reason) const
{
	switch (Reason)
	{
	case EDkGameplayMenuReason::Victory:
		return VictoryMenuTitle;
	case EDkGameplayMenuReason::Defeat:
		return DefeatMenuTitle;
	case EDkGameplayMenuReason::Pause:
	default:
		return PauseMenuTitle;
	}
}

FGameplayTag UDkGameplayWidget::GetMenuAudioTagForReason(EDkGameplayMenuReason Reason) const
{
	switch (Reason)
	{
	case EDkGameplayMenuReason::Victory:
		return VictoryMenuAudioTag;
	case EDkGameplayMenuReason::Defeat:
		return DefeatMenuAudioTag;
	case EDkGameplayMenuReason::Pause:
	default:
		return PauseMenuAudioTag;
	}
}

void UDkGameplayWidget::ApplyMenuAudio(EDkGameplayMenuReason Reason)
{
	if (UDkMusicSubsystem* MusicSubsystem{ GetMusicSubsystem() })
	{
		MusicSubsystem->ApplyMenuAudio(GetMenuAudioTagForReason(Reason));
	}
}

UDkMusicSubsystem* UDkGameplayWidget::GetMusicSubsystem() const
{
	return UDkMusicSubsystem::Get(this);
}

void UDkGameplayWidget::PlayShopWidgetPopUpAnimation(bool bPlayForward)
{
	if (bPlayForward)
	{
		PlayAnimationForward(ShopWidgetPopUpAnimation);
	}
	else
	{
		PlayAnimationReverse(ShopWidgetPopUpAnimation);
	}
}

void UDkGameplayWidget::SetOwningPawnInputEnabled(bool bPawnInputEnabled)
{
	if (bPawnInputEnabled)
	{
		GetOwningPlayerPawn()->EnableInput(GetOwningPlayer());
	}
	else
	{
		GetOwningPlayerPawn()->DisableInput(GetOwningPlayer());
	}
}

void UDkGameplayWidget::SetMouseCursorVisibility(bool bShowMouseCursor)
{
	if (APlayerController* PlayerController{ GetOwningPlayer() })
	{
		PlayerController->bShowMouseCursor = bShowMouseCursor;
	}
}

void UDkGameplayWidget::FocusInputToGameAndUI()
{
	FInputModeGameAndUI GameAndUIInputMode;
	GameAndUIInputMode.SetHideCursorDuringCapture(false);
	if (APlayerController* PlayerController{ GetOwningPlayer() })
	{
		PlayerController->SetInputMode(GameAndUIInputMode);
	}
}

void UDkGameplayWidget::FocusInputToGameOnly()
{
	FInputModeGameOnly GameOnlyInputMode;
	if (APlayerController* PlayerController{ GetOwningPlayer() })
	{
		PlayerController->SetInputMode(GameOnlyInputMode);
	}
}
