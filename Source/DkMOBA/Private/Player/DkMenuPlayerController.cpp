#include "Player/DkMenuPlayerController.h"
#include "Blueprint/UserWidget.h"

void ADkMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetInputMode(FInputModeUIOnly{});
	SetShowMouseCursor(true);

	if (HasAuthority() && IsLocalPlayerController())
	{
		SpawnMenuWidget();
	}
}

void ADkMenuPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	if (IsLocalPlayerController())
	{
		SpawnMenuWidget();
	}
}

void ADkMenuPlayerController::SpawnMenuWidget()
{
	if (MenuWidgetClass)
	{
		MenuWidget = CreateWidget<UUserWidget>(this, MenuWidgetClass);
		if (MenuWidget)
		{
			MenuWidget->AddToViewport();
		}
	}
}
