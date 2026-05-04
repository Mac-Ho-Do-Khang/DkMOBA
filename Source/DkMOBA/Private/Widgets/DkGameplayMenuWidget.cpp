#include "Widgets/DkGameplayMenuWidget.h"
#include "Components/TextBlock.h"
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

void UDkGameplayMenuWidget::OnMainMenuButtonClicked()
{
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
