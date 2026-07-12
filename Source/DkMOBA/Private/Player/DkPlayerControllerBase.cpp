#include "Player/DkPlayerControllerBase.h"
#include "Character/DkPlayerCharacter.h"
#include "Net/UnrealNetwork.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Widgets/DkGameplayWidget.h"

void ADkPlayerControllerBase::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	DkPlayerCharacter = Cast<ADkPlayerCharacter>(InPawn);
	if (DkPlayerCharacter)
	{
		DkPlayerCharacter->ServerInit();
		DkPlayerCharacter->SetGenericTeamId(TeamID); // Ensure the possessed character has the same team ID as the controller
	}
}

void ADkPlayerControllerBase::AcknowledgePossession(APawn* NewPawn)
{
	Super::AcknowledgePossession(NewPawn);

	DkPlayerCharacter = Cast<ADkPlayerCharacter>(NewPawn);
	if (DkPlayerCharacter)
	{
		DkPlayerCharacter->ClientInit();
		SpawnGameplayWidget();
	}
}

void ADkPlayerControllerBase::OnMatchFinished(AActor* FocusedTarget, int WinningTeamId)
{
	if (!HasAuthority())
	{
		return;
	}

	DkPlayerCharacter->DisableInput(this);

	Client_MatchFinished(FocusedTarget, WinningTeamId);
}

void ADkPlayerControllerBase::ShowMatchResult()
{
	if (GameplayWidget)
	{
		GameplayWidget->ShowGameplayMenu(PendingMenuReason);
	}
}

void ADkPlayerControllerBase::Client_MatchFinished_Implementation(AActor* FocusedTarget, int WinningTeamId)
{
	SetViewTargetWithBlend(FocusedTarget, MatchFinishCameraBlendTime);

	// Remember the outcome now; the result screen (with its title and audio) is shown after the camera blend.
	PendingMenuReason = (WinningTeamId == TeamID.GetId())
		? EDkGameplayMenuReason::Victory
		: EDkGameplayMenuReason::Defeat;

	FTimerHandle ShowMatchResultTimerHandle;
	GetWorldTimerManager().SetTimer(
		ShowMatchResultTimerHandle, this, &ADkPlayerControllerBase::ShowMatchResult, MatchResultDisplayDelay
	);
}

void ADkPlayerControllerBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkPlayerControllerBase, TeamID); // Replicate the team ID to all clients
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
		GameplayWidget->ConfigureAbilitiesDisplay(DkPlayerCharacter->GetActiveAbilitiesBindings());
	}
}

FGenericTeamId ADkPlayerControllerBase::GetGenericTeamId() const
{
	return TeamID;
}

void ADkPlayerControllerBase::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TeamID = NewTeamID;
}

void ADkPlayerControllerBase::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem{ GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() };
	if (InputSubsystem)
	{
		InputSubsystem->RemoveMappingContext(UIInputMappingContext); // Ensure only one instance of the mapping context
		InputSubsystem->AddMappingContext(UIInputMappingContext, 1);
	}

	UEnhancedInputComponent* EnhancedInputComponent{ Cast<UEnhancedInputComponent>(InputComponent) };
	if (EnhancedInputComponent)
	{
		EnhancedInputComponent->BindAction(
			ShopWidgetToggleInputAction, ETriggerEvent::Triggered, this, &ADkPlayerControllerBase::ToggleShopWidget
		);
		EnhancedInputComponent->BindAction(
			GameplayMenuToggleInputAction, ETriggerEvent::Triggered, this, &ADkPlayerControllerBase::ToggleGameplayMenuWidget
		);
	}
}

void ADkPlayerControllerBase::ToggleShopWidget()
{
	if (GameplayWidget)
	{
		GameplayWidget->ToggleShopWidget();
	}
}

void ADkPlayerControllerBase::ToggleGameplayMenuWidget()
{
	if (GameplayWidget)
	{
		GameplayWidget->ToggleGameplayMenuWidget();
	}
}