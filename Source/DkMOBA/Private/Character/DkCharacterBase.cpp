#include "Character/DkCharacterBase.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Audio/DkContextEffectComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "DkMOBA/DkMOBA.h"			// Get custom channel for tracing
#include "GameFramework/CharacterMovementComponent.h"
#include "GameplayTagContainer.h"
#include "GAS/DkAbilitySystemComponent.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "GAS/DkAttributeSet.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"
#include "Widgets/DkOverHeadStatsGaugeWidget.h"

ADkCharacterBase::ADkCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Disable collision for the character's mesh to prevent unintended interactions
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_DkSpringArm, ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_DkTarget, ECR_Ignore);

	// Initialize the ability system component and attribute set for this character
	DkAbilitySystemComponent = CreateDefaultSubobject<UDkAbilitySystemComponent>(TEXT("DkAbilitySystemComponent"));
	DkAttributeSet = CreateDefaultSubobject<UDkAttributeSet>(TEXT("DkAttributeSet"));

	// Create the widget component for displaying overhead stats (e.g., health bar, mana bar)
	OverheadStatsWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverheadStatsWidgetComponent"));
	OverheadStatsWidgetComponent->SetupAttachment(GetRootComponent());

	BindGameplayAttributeChangeDelegates();

	AIPerceptionStimuliSourceComponent = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("AIPerceptionStimuliSourceComponent"));

	// Plays footstep/motion sounds and particles driven by anim notifies; assign its data asset per character.
	ContextEffectComponent = CreateDefaultSubobject<UDkContextEffectComponent>(TEXT("ContextEffectComponent"));
}

void ADkCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (NewController && !NewController->IsPlayerController())
	{
		ServerInit(); // Proceed here if being possessed by an AI controller
	}
}

void ADkCharacterBase::ServerInit()
{
	DkAbilitySystemComponent->InitAbilityActorInfo(this, this);
	DkAbilitySystemComponent->ServerInitASC();
}

void ADkCharacterBase::ClientInit()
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

	// Store the initial relative transform of the mesh to use when enabling ragdoll
	RagdollMeshRelativeTransform = GetMesh()->GetRelativeTransform();

	AIPerceptionStimuliSourceComponent->RegisterForSense(UAISense_Sight::StaticClass());
}

void ADkCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

UAbilitySystemComponent* ADkCharacterBase::GetAbilitySystemComponent() const
{
	return DkAbilitySystemComponent;
}

void ADkCharacterBase::ServerSendGameplayEventToSelf_Implementation(const FGameplayTag& EventTag, const FGameplayEventData& Payload)
{
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, EventTag, Payload);
}

bool ADkCharacterBase::ServerSendGameplayEventToSelf_Validate(const FGameplayTag& EventTag, const FGameplayEventData& Payload)
{
	return true; // No specific validation logic needed for this function
}

void ADkCharacterBase::BindGameplayAttributeChangeDelegates()
{
	if (DkAbilitySystemComponent)
	{
		DkAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusDeadTag())
			.AddUObject(this, &ADkCharacterBase::OnCharacterDeathStatusUpdated);
		DkAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusStunnedTag())
			.AddUObject(this, &ADkCharacterBase::OnCharacterStunStatusUpdated);
		DkAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusAimingTag())
			.AddUObject(this, &ADkCharacterBase::OnCharacterAimingStatusUpdated);
		DkAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusFocusingTag())
			.AddUObject(this, &ADkCharacterBase::OnCharacterFocusingStatusUpdated);

		DkAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			UDkAttributeSet::GetMoveSpeedAttribute()).AddUObject(this, &ADkCharacterBase::OnMoveSpeedAttributeChanged);
		DkAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			UDkAttributeSet::GetMaxHealthAttribute()).AddUObject(this, &ADkCharacterBase::OnMaxHealthAttributeChanged);
		DkAbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
			UDkAttributeSet::GetMaxManaAttribute()).AddUObject(this, &ADkCharacterBase::OnMaxManaAttributeChanged);
	}
}

void ADkCharacterBase::OnMoveSpeedAttributeChanged(const FOnAttributeChangeData& Data)
{
	GetCharacterMovement()->MaxWalkSpeed = Data.NewValue;
}

void ADkCharacterBase::OnMaxHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	if (IsValid(DkAttributeSet))
	{
		DkAttributeSet->RescaleHealthOnMaxHealthChanged();
	}
}

void ADkCharacterBase::OnMaxManaAttributeChanged(const FOnAttributeChangeData& Data)
{
	if (IsValid(DkAttributeSet))
	{
		DkAttributeSet->RescaleManaOnMaxManaChanged();
	}
}

void ADkCharacterBase::OnCharacterFocusingStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	bIsInFocusMode = NewCount > 0;
}

const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>& ADkCharacterBase::GetActiveAbilitiesBindings() const
{
	return DkAbilitySystemComponent->GetActiveAbilitiesBindings();
}

void ADkCharacterBase::UpgradeAbilityWithInputID(EDkAbilityInputID AbilityInputID)
{
	if (DkAbilitySystemComponent)
	{
		DkAbilitySystemComponent->ServerUpgradeAbilityWithInputID(AbilityInputID);
	}
}

void ADkCharacterBase::OnCharacterDeathStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (NewCount > 0)
	{
		Die();
	}
	else
	{
		Respawn();
	}
}

void ADkCharacterBase::OnCharacterStunStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (IsDead())
	{
		return;
	}

	if (NewCount > 0)
	{
		OnStunned();
		/// @remarks Ongoing montages will be automatically interrupted when the character gets stunned only when
		/// those montages use the same slot as the stun montage. Such logic isn't explicitly implemented here.
		PlayAnimMontage(StunMontage);
	}
	else
	{
		OnUnstunned();
		StopAnimMontage(StunMontage);
	}
}

void ADkCharacterBase::UpdateAimingState(bool bIsAiming)
{
	bUseControllerRotationYaw = bIsAiming;
	GetCharacterMovement()->bOrientRotationToMovement = !bIsAiming;
	OnCharacterAimingStatusChanged(bIsAiming);
}

void ADkCharacterBase::OnCharacterAimingStatusUpdated(const FGameplayTag CallbackTag, int32 NewCount)
{
	UpdateAimingState(NewCount != 0);
}

bool ADkCharacterBase::IsAlive() const
{
	return !GetAbilitySystemComponent()->HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusDeadTag());
}

bool ADkCharacterBase::IsDead() const
{
	return GetAbilitySystemComponent()->HasMatchingGameplayTag(UDkAbilitySystemStatics::GetStatusDeadTag());
}

void ADkCharacterBase::ReviveCharacter()
{
	if (HasAuthority())
	{
		GetAbilitySystemComponent()->RemoveActiveEffectsWithGrantedTags(
			FGameplayTagContainer{ UDkAbilitySystemStatics::GetStatusDeadTag() }
		);
	}
}

void ADkCharacterBase::Die()
{
	OnDead();

	if (DkAbilitySystemComponent)
	{
		DkAbilitySystemComponent->CancelAllAbilities();
	}

	PlayDeathMontage();
	SetOverheadStatsWidgetVisibility(false);
	//GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetAIPerceptionStimuliSourceEnabled(false);
}

void ADkCharacterBase::Respawn()
{
	OnRespawned();
	SetRagdollEnabled(false);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	//GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
	GetMesh()->GetAnimInstance()->StopAllMontages(0.f);
	SetOverheadStatsWidgetVisibility(true);
	SetAIPerceptionStimuliSourceEnabled(true);

	// Move the character to the controller's start spot
	if (HasAuthority() && GetController())
	{
		TWeakObjectPtr<AActor> StartSpot{ GetController()->StartSpot };
		if (StartSpot.IsValid())
		{
			SetActorTransform(StartSpot->GetActorTransform());
		}
	}

	// Restore all attributes
	if (DkAbilitySystemComponent)
	{
		DkAbilitySystemComponent->ApplyFullStatusEffects();
	}
}

void ADkCharacterBase::PlayDeathMontage()
{
	if (DeathMontage)
	{
		float MontageDuration{ PlayAnimMontage(DeathMontage) };

		GetWorldTimerManager().SetTimer(
			DeathMontageTimerHandle,
			this,
			&ADkCharacterBase::OnDeathMontageFinished,
			MontageDuration + DeathMontageFinishOffset
		);
	}
}

void ADkCharacterBase::OnDeathMontageFinished()
{
	if (IsDead())
	{
		// Only enable ragdoll if the character is still dead after the montage finishes, 
		// to avoid cases where the character might have been revived during the montage
		SetRagdollEnabled(true);
	}
}

void ADkCharacterBase::SetRagdollEnabled(bool bEnabled)
{
	if (bEnabled)
	{
		GetMesh()->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		GetMesh()->SetSimulatePhysics(true);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	}
	else
	{
		GetMesh()->SetSimulatePhysics(false);
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetMesh()->AttachToComponent(GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		GetMesh()->SetRelativeTransform(RagdollMeshRelativeTransform);
	}
}

FGenericTeamId ADkCharacterBase::GetGenericTeamId() const
{
	return TeamID;
}

void ADkCharacterBase::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TeamID = NewTeamID;
}

void ADkCharacterBase::OnRep_TeamID()
{
	// The team ID may replicate after the overhead widget is first configured, so refresh
	// the health bar color once the authoritative team is known on this client.
	RefreshOverheadStatsWidgetTeamColor();
}

void ADkCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADkCharacterBase, TeamID); // Replicate the team ID to all clients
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
		OverheadStatsWidget->ConfigureWithASC(DkAbilitySystemComponent, GetAttitudeTowardsLocalPlayer());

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

ETeamAttitude::Type ADkCharacterBase::GetAttitudeTowardsLocalPlayer() const
{
	// The overhead widget is only shown on remote characters, so the reference is the local player's pawn.
	if (APawn* LocalPlayerPawn{ UGameplayStatics::GetPlayerPawn(this, 0) })
	{
		if (const IGenericTeamAgentInterface* LocalTeamAgent{ Cast<IGenericTeamAgentInterface>(LocalPlayerPawn) })
		{
			return LocalTeamAgent->GetTeamAttitudeTowards(*this);
		}
	}

	return ETeamAttitude::Neutral;
}

void ADkCharacterBase::RefreshOverheadStatsWidgetTeamColor()
{
	if (!OverheadStatsWidgetComponent)
	{
		return;
	}

	if (UDkOverHeadStatsGaugeWidget* OverheadStatsWidget{
			Cast<UDkOverHeadStatsGaugeWidget>(OverheadStatsWidgetComponent->GetUserWidgetObject()) })
	{
		OverheadStatsWidget->SetTeamAttitude(GetAttitudeTowardsLocalPlayer());
	}
}

void ADkCharacterBase::SetOverheadStatsWidgetVisibility(bool bVisible, bool bClearTimer)
{
	if (bClearTimer)
	{
		GetWorldTimerManager().ClearTimer(OverheadStatsWidgetVisibilityUpdateTimerHandle);
	}

	if (bVisible)
	{
		ConfigureOverheadStatsWidget();
	}
	else
	{
		OverheadStatsWidgetComponent->SetHiddenInGame(true);
	}
}

void ADkCharacterBase::SetAIPerceptionStimuliSourceEnabled(bool bEnabled)
{
	if (!AIPerceptionStimuliSourceComponent)
	{
		return;
	}

	if (bEnabled)
	{
		AIPerceptionStimuliSourceComponent->RegisterWithPerceptionSystem();
	}
	else
	{
		AIPerceptionStimuliSourceComponent->UnregisterFromPerceptionSystem();
	}
}

FVector ADkCharacterBase::GetCaptureLocalPosition() const
{
	return HeadshotCaptureLocalPosition;
}

FRotator ADkCharacterBase::GetCaptureLocalRotation() const
{
	return HeadshotCaptureLocalRotation;
}
