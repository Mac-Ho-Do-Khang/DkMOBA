#include "Widgets/DkMainMenuWidget.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Components/WidgetSwitcher.h"
#include "Framework/DkGameInstance.h"

void UDkMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	DkGameInstance = GetGameInstance<UDkGameInstance>();
	if (DkGameInstance)
	{
		DkGameInstance->OnLoginCompleted.AddUObject(this, &UDkMainMenuWidget::LoginCompleted);
	}

	LoginButton->OnClicked.AddDynamic(this, &UDkMainMenuWidget::OnLoginButtonClicked);
}

void UDkMainMenuWidget::OnLoginButtonClicked()
{
	UE_LOG(LogTemp, Log, TEXT("Login button clicked!"));
	if (DkGameInstance)
	{
		DkGameInstance->ClientAccountPortalLogin();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("DkGameInstance is null! Cannot initiate login process."));
	}
}

void UDkMainMenuWidget::LoginCompleted(bool bSuccess, const FString& PlayerNickname, const FString& ErrorMessage)
{
	UE_LOG(LogTemp, Log, TEXT("Login completed! Success: %s, PlayerNickname: %s, ErrorMessage: %s"), bSuccess ? TEXT("true") : TEXT("false"), *PlayerNickname, *ErrorMessage);
}
