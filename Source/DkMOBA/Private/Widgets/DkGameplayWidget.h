#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkGameplayWidget.generated.h"

class UAbilitySystemComponent;
class UCanvasPanel;
class UDkAbilityListView;
class UDkCrosshairWidget;
class UDkGameplayMenuWidget;
class UDkInventoryWidget;
class UDkMatchStatWidget;
class UDkShopWidget;
class UDkSkeletalMeshActorRendererWidget;
class UDkStatsGaugeWidget;
class UDkValueGaugeWidget;
class UGameplayAbility;
class UWidgetAnimation;
class UWidgetSwitcher;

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

// ----------------------------------------------------------------------------
//						Attribute & Stat Gauges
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
//						Abilities
// ----------------------------------------------------------------------------

public:

	/** @brief Configures the widget to display the specified abilities' information. */
	void ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> AbilitiesBindings);

private:

	/** @brief List view widget for displaying the player's abilities */
	UPROPERTY(meta = (BindWidget))
	UDkAbilityListView* AbilityListView;

// ----------------------------------------------------------------------------
//						Shop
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

	/** @brief Plays the shop widget pop-up animation in the specified direction. */
	void PlayShopWidgetPopUpAnimation(bool bPlayForward);

// ----------------------------------------------------------------------------
//						Inventory
// ----------------------------------------------------------------------------

private:

	/** @brief Widget for displaying the in-game inventory */
	UPROPERTY(meta = (BindWidget))
	UDkInventoryWidget* InventoryWidget;

// ----------------------------------------------------------------------------
//						Gameplay Menu
// ----------------------------------------------------------------------------

public:

	/** @brief Toggles the visibility of the gameplay menu widget. */
	UFUNCTION()
	void ToggleGameplayMenuWidget();

	/** @brief Shows the gameplay menu widget and sets the input mode to focus on both the game and UI. */
	void ShowGameplayMenuWidget();

	/** @brief Sets the title text of the gameplay menu widget. */
	void SetGameplayMenuWidgetTitle(const FString& NewTitle);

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

// ----------------------------------------------------------------------------
//						Other HUD Widgets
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
//						Input & Cursor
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
