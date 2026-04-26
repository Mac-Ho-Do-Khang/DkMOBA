#include "Player/DkPlayerControllerBase.h"
#include "Character/DkPlayerCharacter.h"
#include "Widgets/DkGameplayWidget.h"

void ADkPlayerControllerBase::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	DkPlayerCharacter = Cast<ADkPlayerCharacter>(InPawn);
	if (DkPlayerCharacter)
	{
		DkPlayerCharacter->Init_ServerSide();
	}
}

void ADkPlayerControllerBase::AcknowledgePossession(APawn* NewPawn)
{
	Super::AcknowledgePossession(NewPawn);

	DkPlayerCharacter = Cast<ADkPlayerCharacter>(NewPawn);
	if (DkPlayerCharacter)
	{
		DkPlayerCharacter->Init_ClientSide();
		SpawnGameplayWidget();
	}
}

void ADkPlayerControllerBase::SpawnGameplayWidget()
{
	/// @note In Peer-to-peer model, one client will also be the listening server, thus this function
	/// will be called twice on that specific machine.
	if (!IsLocalPlayerController())
	{
		return; // Only proceed as a client
	}

	GameplayWidget = CreateWidget<UDkGameplayWidget>(this, GameplayWidgetClass);
	if (GameplayWidget)
	{
		GameplayWidget->AddToViewport();
	}
}
