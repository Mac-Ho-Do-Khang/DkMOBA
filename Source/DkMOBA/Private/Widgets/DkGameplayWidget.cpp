#include "Widgets/DkGameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/CanvasPanel.h"
#include "Components/WidgetSwitcher.h"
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
		MainWidgetSwitcher->SetActiveWidget(GameplayWidgetRootPanel);
		SetOwningPawnInputEnabled(true);
		SetMouseCursorVisibility(false);
		FocusInputToGameOnly();
	}
	else
	{
		ShowGameplayMenuWidget();
	}
}

void UDkGameplayWidget::ShowGameplayMenuWidget()
{
	MainWidgetSwitcher->SetActiveWidget(GameplayMenuWidgetRootPanel);
	SetOwningPawnInputEnabled(false);
	SetMouseCursorVisibility(true);
	FocusInputToGameAndUI();
}

void UDkGameplayWidget::SetGameplayMenuWidgetTitle(const FString& NewTitle)
{
	GameplayMenuWidget->SetMenuTitleText(NewTitle);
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
