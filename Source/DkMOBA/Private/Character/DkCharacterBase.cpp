#include "Character/DkCharacterBase.h"

#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "GAS/DkAbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"
#include "Kismet/GameplayStatics.h"
#include "Widgets/DkOverHeadStatsGaugeWidget.h"

ADkCharacterBase::ADkCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Disable collision for the character's mesh to prevent unintended interactions
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Initialize the ability system component and attribute set for this character
	DkAbilitySystemComponent = CreateDefaultSubobject<UDkAbilitySystemComponent>(TEXT("DkAbilitySystemComponent"));
	DkAttributeSet = CreateDefaultSubobject<UDkAttributeSet>(TEXT("DkAttributeSet"));

	// Create the widget component for displaying overhead stats (e.g., health bar, mana bar)
	OverheadStatsWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadStatsWidgetComponent"));
	OverheadStatsWidgetComponent->SetupAttachment(GetRootComponent());
}

void ADkCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (NewController && !NewController->IsPlayerController())
	{
		Init_ServerSide(); // Proceed here if being possessed by an AI controller
	}
}

void ADkCharacterBase::Init_ServerSide()
{
	// Initialize the ability system component with the character as both the owner and avatar
	DkAbilitySystemComponent->InitAbilityActorInfo(this, this);

	// Apply the initial gameplay effects to set up the character's attributes and passive effects
	DkAbilitySystemComponent->ApplyInitialEffects();

	// Grant the initial abilities to the character
	DkAbilitySystemComponent->GrantInitialAbilities();
}

void ADkCharacterBase::Init_ClientSide()
{
	// Initialize the ability system component with the character as both the owner and avatar
	DkAbilitySystemComponent->InitAbilityActorInfo(this, this);
}

bool ADkCharacterBase::IsLocallyControlledByPlayer() const
{
	return GetController() && GetController()->IsLocalPlayerController();
}

void ADkCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	ConfigureOverheadStatsWidget();
}

void ADkCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

UAbilitySystemComponent* ADkCharacterBase::GetAbilitySystemComponent() const
{
	return DkAbilitySystemComponent;
}

void ADkCharacterBase::ConfigureOverheadStatsWidget()
{
	if (!OverheadStatsWidgetComponent)
	{
		return;
	}

	// Make sure not to show the overhead stats widget for our own character
	if (IsLocallyControlledByPlayer())
	{
		OverheadStatsWidgetComponent->SetHiddenInGame(true);
		return;
	}

	UDkOverHeadStatsGaugeWidget* OverheadStatsWidget { 
		Cast<UDkOverHeadStatsGaugeWidget>(OverheadStatsWidgetComponent->GetUserWidgetObject()) 
	};
	if (OverheadStatsWidget)
	{
		OverheadStatsWidgetComponent->SetHiddenInGame(false);
		OverheadStatsWidget->ConfigureWithASC(DkAbilitySystemComponent);

		GetWorldTimerManager().ClearTimer(OverheadStatsWidgetVisibilityUpdateTimerHandle);
		GetWorldTimerManager().SetTimer(
			OverheadStatsWidgetVisibilityUpdateTimerHandle,
			this,
			&ADkCharacterBase::UpdateOverheadStatsWidgetVisibility,
			OverheadStatsWidgetVisibilityUpdateInterval,
			true // Looping
		);
	}
}

void ADkCharacterBase::UpdateOverheadStatsWidgetVisibility()
{
	APawn* LocalPlayerPawn{ UGameplayStatics::GetPlayerPawn(this, 0)};
	if (LocalPlayerPawn)
	{
		double DistanceSquared{ FVector::DistSquared(LocalPlayerPawn->GetActorLocation(), GetActorLocation()) };
		bool bShouldBeHidden{ DistanceSquared > OverheadStatsWidgetVisibilityDistanceSquared };
		OverheadStatsWidgetComponent->SetHiddenInGame(bShouldBeHidden);
	}
}
