#include "Widgets/DkGameplayMenuWidget.h"
#include "Components/TextBlock.h"
#include "Framework/DkGameInstance.h"
#include "Kismet/KismetSystemLibrary.h"

void UDkGameplayMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	MainMenuButton->OnClicked.AddDynamic(this, &UDkGameplayMenuWidget::OnMainMenuButtonClicked);
	QuitButton->OnClicked.AddDynamic(this, &UDkGameplayMenuWidget::OnQuitButtonClicked);
}

FOnButtonClickedEvent& UDkGameplayMenuWidget::GetOnResumeButtonClickedEventDelegate()
{
	return ResumeButton->OnClicked;
}

void UDkGameplayMenuWidget::SetResumeButtonVisibility(bool bVisible)
{
	if (ResumeButton)
	{
		ResumeButton->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UDkGameplayMenuWidget::OnMainMenuButtonClicked()
{
	if (UDkGameInstance* DkGameInstance{ GetGameInstance<UDkGameInstance>() })
	{
		DkGameInstance->ReturnToMainMenu();
	}
}

void UDkGameplayMenuWidget::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, true);
}

void UDkGameplayMenuWidget::SetMenuTitleText(const FString& NewTitle)
{
	if (MenuTitleText)
	{
		MenuTitleText->SetText(FText::FromString(NewTitle));
	}
}
