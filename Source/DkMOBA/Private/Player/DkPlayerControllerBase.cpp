#include "Player/DkPlayerControllerBase.h"
#include "Character/DkPlayerCharacter.h"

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
	}
}
