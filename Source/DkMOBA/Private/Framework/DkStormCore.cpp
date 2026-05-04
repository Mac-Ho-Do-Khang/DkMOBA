#include "Framework/DkStormCore.h"
#include "AIController.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GenericTeamAgentInterface.h"
#include "Net/UnrealNetwork.h"

ADkStormCore::ADkStormCore()
{
	PrimaryActorTick.bCanEverTick = true;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(GetRootComponent());

	GroundDecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("DecalComponent"));
	GroundDecalComponent->SetupAttachment(GetRootComponent());

	InfluenceRange = CreateDefaultSubobject<USphereComponent>(TEXT("InfluenceRange"));
	InfluenceRange->SetupAttachment(GetRootComponent());
	InfluenceRange->SetSphereRadius(InfluenceRadius);
	InfluenceRange->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	InfluenceRange->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	InfluenceRange->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Overlap);
	InfluenceRange->OnComponentBeginOverlap.AddDynamic(this, &ADkStormCore::OnNewInfluenceInRange);
	InfluenceRange->OnComponentEndOverlap.AddDynamic(this, &ADkStormCore::OnNewInfluenceOutRange);
}

void ADkStormCore::BeginPlay()
{
	Super::BeginPlay();
	
	FVector TeamOneGoalLocation{ TeamOneGoal ? TeamOneGoal->GetActorLocation() : FVector::ZeroVector };
	FVector TeamTwoGoalLocation{ TeamTwoGoal ? TeamTwoGoal->GetActorLocation() : FVector::ZeroVector };
	FVector DistanceBetweenGoals{ TeamOneGoalLocation - TeamTwoGoalLocation };
	DistanceBetweenGoals.Z = 0.f; // Ignore vertical distance as the core only moves in the horizontal plane.
	TravelLength = DistanceBetweenGoals.Length();
}

void ADkStormCore::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CoreToCapture)
	{
		FVector CoreMoveDirection{ (GetMesh()->GetComponentLocation() - CoreToCapture->GetActorLocation()).GetSafeNormal() };
		CoreToCapture->AddActorWorldOffset(CoreMoveDirection * CoreCapturedSpeed * DeltaTime);
	}
}

void ADkStormCore::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	OwnerAIController = Cast<AAIController>(NewController);
}

void ADkStormCore::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	FName PropertyName{ PropertyChangedEvent.GetPropertyName() };
	if (PropertyName == GET_MEMBER_NAME_CHECKED(ADkStormCore, InfluenceRadius))
	{
		InfluenceRange->SetSphereRadius(InfluenceRadius);

		FVector DecalSize{ GroundDecalComponent->DecalSize };
		GroundDecalComponent->DecalSize = FVector{ DecalSize.X, InfluenceRadius, InfluenceRadius }; // Remain the height, update the other two
	}
}

void ADkStormCore::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION_NOTIFY(ADkStormCore, CoreToCapture, COND_None, REPNOTIFY_Always);
}

float ADkStormCore::GetProgress() const
{
	FVector TeamOneGoalLocation{ TeamOneGoal ? TeamOneGoal->GetActorLocation() : FVector::ZeroVector };
	FVector VectorFromTeamOneToSelf{ GetActorLocation() - TeamOneGoalLocation };
	VectorFromTeamOneToSelf.Z = 0.f; // Ignore vertical distance as the core only moves in the horizontal plane.

	return VectorFromTeamOneToSelf.Length() / TravelLength;
}

void ADkStormCore::OnNewInfluenceInRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*				 OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex,
	bool                 bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor == TeamOneGoal)
	{
		GoalReached(0);
	}
	
	if (OtherActor == TeamTwoGoal)
	{
		GoalReached(1);
	}


	IGenericTeamAgentInterface* OtherTeamInterface{ Cast<IGenericTeamAgentInterface>(OtherActor) };
	if (OtherTeamInterface)
	{
		FGenericTeamId OtherTeamId{ OtherTeamInterface->GetGenericTeamId().GetId() };

		/// @remarks Hardcoded team IDs as there are only two teams in the game.
		if (OtherTeamId == 0)
		{
			TeamOneInfluenceCount++;
		}
		else if (OtherTeamId == 1)
		{
			TeamTwoInfluenceCount++;
		}

		UpdateTeamWeight();
	}
}

void ADkStormCore::OnNewInfluenceOutRange(
	UPrimitiveComponent* OverlappedComponent,
	AActor*              OtherActor,
	UPrimitiveComponent* OtherComp,
	int32                OtherBodyIndex)
{
	IGenericTeamAgentInterface* OtherTeamInterface{ Cast<IGenericTeamAgentInterface>(OtherActor) };
	if (OtherTeamInterface)
	{
		FGenericTeamId OtherTeamId{ OtherTeamInterface->GetGenericTeamId().GetId() };

		/// @remarks Hardcoded team IDs as there are only two teams in the game.
		if (OtherTeamId == 0)
		{
			TeamOneInfluenceCount--;
			if (TeamOneInfluenceCount < 0)
			{
				TeamOneInfluenceCount = 0;
			}
		}
		else if (OtherTeamId == 1)
		{
			TeamTwoInfluenceCount--;
			if (TeamTwoInfluenceCount < 0)
			{
				TeamTwoInfluenceCount = 0;
			}
		}

		UpdateTeamWeight();
	}
}

void ADkStormCore::UpdateTeamWeight()
{
	OnTeamInfluencerCountChanged.Broadcast(TeamOneInfluenceCount, TeamTwoInfluenceCount);

	if (TeamOneInfluenceCount == 0 && TeamTwoInfluenceCount == 0)
	{
		TeamWeight = 0.f;
	}
	else
	{
		float DeltaTeamInfluenceCount{ (float)(TeamOneInfluenceCount - TeamTwoInfluenceCount) };
		float TotalTeamInfluenceCount{ (float)(TeamOneInfluenceCount + TeamTwoInfluenceCount) };
		TeamWeight = DeltaTeamInfluenceCount / TotalTeamInfluenceCount;
	}

	UpdateGoal();

	UE_LOG(LogTemp, Log, TEXT("Team 1 Influence Count: %d"), TeamOneInfluenceCount);
	UE_LOG(LogTemp, Log, TEXT("Team 2 Influence Count: %d"), TeamTwoInfluenceCount);
	UE_LOG(LogTemp, Log, TEXT("Team Weight: %f"), TeamWeight);
}

void ADkStormCore::UpdateGoal()
{
	if (!HasAuthority()
		|| !OwnerAIController
		|| !GetCharacterMovement())
	{
		return;
	}

	if (TeamWeight > 0.f)
	{
		OwnerAIController->MoveToActor(TeamOneGoal);
	}
	else
	{
		OwnerAIController->MoveToActor(TeamTwoGoal);
	}

	float Speed{ MaxMoveSpeed * FMath::Abs(TeamWeight) };
	GetCharacterMovement()->MaxWalkSpeed = Speed;
}

void ADkStormCore::CaptureCore()
{
	// Calculate the speed at which the core should move towards the goal to ensure it reaches the goal when the expand animation finishes.
	float ExpandDuration{ GetMesh()->GetAnimInstance()->Montage_Play(ExpandMontage) };
	CoreCapturedSpeed = FVector::Distance(GetMesh()->GetComponentLocation(), CoreToCapture->GetActorLocation()) / ExpandDuration;

	CoreToCapture->SetActorEnableCollision(false);
	GetCharacterMovement()->MaxWalkSpeed = 0.f;

	FTimerHandle CoreExpandTimerHandle;
	GetWorldTimerManager().SetTimer(
		CoreExpandTimerHandle,
		this,
		&ADkStormCore::OnCoreExpandFinished,
		ExpandDuration
	);
}

void ADkStormCore::OnCoreExpandFinished()
{
	CoreToCapture->SetActorLocation(GetMesh()->GetComponentLocation());
	CoreToCapture->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepWorldTransform, "root");

	GetMesh()->GetAnimInstance()->Montage_Play(CaptureMontage);
}

void ADkStormCore::GoalReached(int WinningTeamId)
{
	OnGoalReached.Broadcast(this, WinningTeamId);

	if (!HasAuthority())
	{
		return;
	}

	MaxMoveSpeed = 0;
	CoreToCapture = WinningTeamId == 0 ? TeamTwoCore: TeamOneCore;
	CaptureCore();
}

void ADkStormCore::OnRep_CoreToCapture()
{
	if (CoreToCapture)
	{
		CaptureCore();
	}
}
