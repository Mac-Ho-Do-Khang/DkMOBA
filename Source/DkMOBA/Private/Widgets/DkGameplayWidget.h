#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkGameplayWidget.generated.h"

class UAbilitySystemComponent;
class UCanvasPanel;
class UDkAbilityListView;
class UDkCrosshairWidget;
class UDkGameplayMenuWidget;
class UDkInventoryWidget;
class UDkMatchStatWidget;
class UDkMusicSubsystem;
class UDkShopWidget;
class UDkSkeletalMeshActorRendererWidget;
class UDkStatsGaugeWidget;
class UDkValueGaugeWidget;
class UGameplayAbility;
class UWidgetAnimation;
class UWidgetSwitcher;

/**
 * @brief The reason the gameplay menu is being shown, which drives its title, audio, and available buttons.
 */
UENUM()
enum class EDkGameplayMenuReason : uint8
{
	/** @brief In-game pause menu; the match keeps running and the player can resume. */
	Pause,
	/** @brief End screen shown when the player's team won. */
	Victory,
	/** @brief End screen shown when the player's team lost. */
	Defeat
};

/**
 * @brief Root HUD widget displayed during gameplay, aggregating all player-facing UI panels.
 *
 * Hosts gauges for health, mana, stats, level progress, the ability list, crosshair,
 * inventory, shop, and the gameplay menu. Provides helpers to toggle sub-widgets
 * and configure ability displays.
 */
UCLASS()
class UDkGameplayWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Called when the widget is constructed; binds the health/mana gauges to the owner's attributes and wires the menu's resume button. */
	virtual void NativeConstruct() override;

private:

	/**
	 * @brief Tag identifying the base in-match HUD state to the game instance's menu audio table.
	 *
	 * Because the combat map is its own level, this is where the in-match track starts.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	FGameplayTag GameMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.Game")) };

// ----------------------------------------------------------------------------
//							Attribute & Stat Gauges
// ----------------------------------------------------------------------------

private:

	/** @brief Cached reference to the owning pawn's ability system component, used to drive the gauges. */
	UPROPERTY()
	UAbilitySystemComponent* OwnerAbilitySystemComponent;

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	UDkValueGaugeWidget* HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	UDkValueGaugeWidget* ManaGauge;

	/** @brief Gauge widget for displaying damage */
	UPROPERTY(meta = (BindWidget))
	UDkStatsGaugeWidget* DamageGauge;

	/** @brief Gauge widget for displaying armor */
	UPROPERTY(meta = (BindWidget))
	UDkStatsGaugeWidget* ArmorGauge;

	/** @brief Gauge widget for displaying movement speed */
	UPROPERTY(meta = (BindWidget))
	UDkStatsGaugeWidget* MoveSpeedGauge;

	/** @brief Gauge widget for displaying intelligence */
	UPROPERTY(meta = (BindWidget))
	UDkStatsGaugeWidget* IntelligenceGauge;

	/** @brief Gauge widget for displaying strength */
	UPROPERTY(meta = (BindWidget))
	UDkStatsGaugeWidget* StrengthGauge;

// ----------------------------------------------------------------------------
//									Abilities
// ----------------------------------------------------------------------------

public:

	/** @brief Configures the widget to display the specified abilities' information. */
	void ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> AbilitiesBindings);

private:

	/** @brief List view widget for displaying the player's abilities */
	UPROPERTY(meta = (BindWidget))
	UDkAbilityListView* AbilityListView;

// ----------------------------------------------------------------------------
//									Shop
// ----------------------------------------------------------------------------

public:

	/** @brief Toggles the visibility of the shop widget and plays the corresponding pop-up animation. */
	void ToggleShopWidget();

private:

	/** @brief Widget for displaying the in-game shop */
	UPROPERTY(meta = (BindWidget))
	UDkShopWidget* ShopWidget;

	/** @brief Cached reference to the shop widget pop-up animation */
	UPROPERTY(Transient, meta=(BindWidgetAnim))
	UWidgetAnimation* ShopWidgetPopUpAnimation;

	/** @brief Tag identifying the shop pop-up to the game instance's menu audio table. */
	UPROPERTY(EditDefaultsOnly, Category = "Shop|Audio")
	FGameplayTag ShopMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.Shop")) };

	/** @brief Plays the shop widget pop-up animation in the specified direction. */
	void PlayShopWidgetPopUpAnimation(bool bPlayForward);

// ----------------------------------------------------------------------------
//								Inventory
// ----------------------------------------------------------------------------

private:

	/** @brief Widget for displaying the in-game inventory */
	UPROPERTY(meta = (BindWidget))
	UDkInventoryWidget* InventoryWidget;

// ----------------------------------------------------------------------------
//								Gameplay Menu
// ----------------------------------------------------------------------------

public:

	/** @brief Toggles the pause menu: opens it (as a pause) if hidden, or resumes gameplay if shown. */
	UFUNCTION()
	void ToggleGameplayMenuWidget();

	/**
	 * @brief Shows the gameplay menu for the given reason, applying the matching title, audio, and buttons.
	 *
	 * @param Reason Whether this is a pause, victory, or defeat presentation.
	 */
	void ShowGameplayMenu(EDkGameplayMenuReason Reason);

private:

	/** @brief Widget for displaying the gameplay menu */
	UPROPERTY(meta = (BindWidget))
	UDkGameplayMenuWidget* GameplayMenuWidget;

	/** @brief Widget switcher for toggling between the main HUD and the gameplay menu panels */
	UPROPERTY(meta = (BindWidget))
	UWidgetSwitcher* MainWidgetSwitcher;

	/** @brief Root canvas panel for the main HUD (the switcher's default active panel) */
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* GameplayWidgetRootPanel;

	/** @brief Root canvas panel for the gameplay menu (the switcher's menu panel) */
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* GameplayMenuWidgetRootPanel;

	/** @brief The title shown on the pause menu. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Menu")
	FString PauseMenuTitle{ TEXT("Paused") };

	/** @brief The title shown on the victory end screen. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Menu")
	FString VictoryMenuTitle{ TEXT("Victory!") };

	/** @brief The title shown on the defeat end screen. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Menu")
	FString DefeatMenuTitle{ TEXT("Defeat!") };

	/** @brief Tag identifying the pause presentation to the game instance's menu audio table. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Menu|Audio")
	FGameplayTag PauseMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.Pause")) };

	/** @brief Tag identifying the victory presentation to the game instance's menu audio table. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Menu|Audio")
	FGameplayTag VictoryMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.Victory")) };

	/** @brief Tag identifying the defeat presentation to the game instance's menu audio table. */
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay Menu|Audio")
	FGameplayTag DefeatMenuAudioTag{ FGameplayTag::RequestGameplayTag(FName("Menu.Audio.Defeat")) };

	/** @brief Switches to the menu panel and hands input to the UI (shared by all menu reasons). */
	void EnterGameplayMenuState();

	/** @brief Switches back to the HUD panel and returns input to gameplay (used when resuming from pause). */
	void ExitGameplayMenuState();

	/** @brief Returns the configured menu title for the given reason. */
	FString GetMenuTitleForReason(EDkGameplayMenuReason Reason) const;

	/** @brief Returns the menu audio tag configured for the given reason. */
	FGameplayTag GetMenuAudioTagForReason(EDkGameplayMenuReason Reason) const;

	/** @brief Applies the audio behavior configured for the given menu reason's tag. */
	void ApplyMenuAudio(EDkGameplayMenuReason Reason);

	/** @brief Returns the game instance's music subsystem, or null if unavailable (e.g. dedicated server). */
	UDkMusicSubsystem* GetMusicSubsystem() const;

// ----------------------------------------------------------------------------
//								Other HUD Widgets
// ----------------------------------------------------------------------------

private:

	/** @brief Widget for rendering the player's character model */
	UPROPERTY(meta = (BindWidget))
	UDkSkeletalMeshActorRendererWidget* CharacterRendererWidget;

	/** @brief Widget for displaying match statistics */
	UPROPERTY(meta = (BindWidget))
	UDkMatchStatWidget* MatchStatWidget;

	/** @brief Widget for displaying the aiming crosshair */
	UPROPERTY(meta = (BindWidget))
	UDkCrosshairWidget* CrosshairWidget;

// ----------------------------------------------------------------------------
//								Input & Cursor
// ----------------------------------------------------------------------------

private:

	/** @brief Enables or disables input for the owning pawn. */
	void SetOwningPawnInputEnabled(bool bPawnInputEnabled);

	/** @brief Shows or hides the mouse cursor. */
	void SetMouseCursorVisibility(bool bShowMouseCursor);

	/** @brief Configures the input mode to focus on both the game and UI. */
	void FocusInputToGameAndUI();

	/** @brief Configures the input mode to focus on the game only. */
	void FocusInputToGameOnly();

};
