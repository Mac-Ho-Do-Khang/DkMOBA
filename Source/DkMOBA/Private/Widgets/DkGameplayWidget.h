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
 * 
 */
UCLASS()
class UDkGameplayWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	/** @brief Native construct override */
	virtual void NativeConstruct() override;

	/** @brief Configures the widget to display the specified abilities' information. */
	void ConfigureAbilitiesDisplay(const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>> AbilitiesBindings);

	/** @brief Toggles the visibility of the shop widget and plays the corresponding pop-up animation. */
	void ToggleShopWidget();

	/** @brief Toggles the visibility of the inventory widget. */
	UFUNCTION()
	void ToggleGameplayMenuWidget();
	
	/** @brief Shows the gameplay menu widget and sets the input mode to focus on both the game and UI. */
	void ShowGameplayMenuWidget();

	/** @brief Sets the title text of the gameplay menu widget. */
	void SetGameplayMenuWidgetTitle(const FString& NewTitle);
	
private:

	/** @brief Gauge widget for displaying health */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> HealthGauge;

	/** @brief Gauge widget for displaying mana */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkValueGaugeWidget> ManaGauge;

	/** @brief Gauge widget for displaying damage */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkStatsGaugeWidget> DamageGauge;

	/** @brief Gauge widget for displaying armor */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkStatsGaugeWidget> ArmorGauge;

	/** @brief Gauge widget for displaying movement speed */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkStatsGaugeWidget> MoveSpeedGauge;

	/** @brief Gauge widget for displaying attack speed */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkStatsGaugeWidget> IntelligenceGauge;

	/** @brief Gauge widget for displaying attack speed */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkStatsGaugeWidget> StrengthGauge;

	/** @brief List view widget for displaying the player's abilities */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkAbilityListView> AbilityListView;

	/** @brief Widget for displaying the in-game shop */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkShopWidget> ShopWidget;
	/** @brief Widget for displaying the in-game inventory */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkInventoryWidget> InventoryWidget;

	/** @brief Widget for rendering the player's character model */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkSkeletalMeshActorRendererWidget> CharacterRendererWidget;

	/** @brief Widget for displaying match statistics */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkMatchStatWidget> MatchStatWidget;

	/** @brief Widget for displaying the gameplay menu */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkGameplayMenuWidget> GameplayMenuWidget;

	/** @brief Widget switcher for managing the visibility of different UI panels */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidgetSwitcher> MainWidgetSwitcher;

	/** @brief Root canvas panel for the entire gameplay widget */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> GameplayWidgetRootPanel;

	/** Root canvas panel for the gameplay menu widget. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> GameplayMenuWidgetRootPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDkCrosshairWidget> CrosshairWidget;

	/** @brief Cached reference to the owning pawn's ability system component */
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> OwnerAbilitySystemComponent;

	/** @brief Cached reference to the shop widget pop-up animation */
	UPROPERTY(Transient, meta=(BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> ShopWidgetPopUpAnimation;

	/** @brief Plays the shop widget pop-up animation in the specified direction. */
	void PlayShopWidgetPopUpAnimation(bool bPlayForward);

	/** @brief Enables or disables input for the owning pawn. */
	void SetOwningPawnInputEnabled(bool bPawnInputEnabled);

	/** @brief Shows or hides the mouse cursor. */
	void SetMouseCursorVisibility(bool bShowMouseCursor);

	/** @brief Configures the input mode to focus on both the game and UI. */
	void FocusInputToGameAndUI();

	/** @brief Configures the input mode to focus on the game only. */
	void FocusInputToGameOnly();

};
