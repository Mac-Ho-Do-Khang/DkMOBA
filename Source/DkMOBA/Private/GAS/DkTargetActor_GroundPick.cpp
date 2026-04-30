#include "GAS/DkTargetActor_GroundPick.h"
#include "Abilities/GameplayAbility.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/DecalComponent.h"
#include "DkMOBA/DkMOBA.h" // Get the custom channel for tracing
#include "Engine/OverlapResult.h"
#include "GenericTeamAgentInterface.h"

ADkTargetActor_GroundPick::ADkTargetActor_GroundPick()
{
	PrimaryActorTick.bCanEverTick = true;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent")));

	DecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("TargetingDecal"));
	DecalComponent->SetupAttachment(GetRootComponent());
}

void ADkTargetActor_GroundPick::ConfirmTargetingAndContinue()
{
	TArray<FOverlapResult> OverlapResults;

	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn); // Only consider pawns for the overlap

	FCollisionShape CollisionShape;
	CollisionShape.SetSphere(TraceRadius);

	GetWorld()->OverlapMultiByObjectType(
		OverlapResults, GetActorLocation(), FQuat::Identity, ObjectQueryParams, CollisionShape
	);

	TSet<AActor*> UniqueTargetActors;

	IGenericTeamAgentInterface* OwnerTeamInterface{};
	if (OwningAbility)
	{
		OwnerTeamInterface = Cast<IGenericTeamAgentInterface>(OwningAbility->GetAvatarActorFromActorInfo());
	}

	for (const FOverlapResult& OverlapResult : OverlapResults)
	{
		if (!OwnerTeamInterface)
		{
			continue;
		}

		AActor* OverlappedActor = OverlapResult.GetActor();
		if (!bShouldTargetFriendlyActors && OwnerTeamInterface->GetTeamAttitudeTowards(*OverlappedActor) == ETeamAttitude::Friendly)
		{
			// Skip friendly actors if we're not targeting them
			continue;
		}
		if (!bShouldTargetHostileActors && OwnerTeamInterface->GetTeamAttitudeTowards(*OverlappedActor) == ETeamAttitude::Hostile)
		{
			// Skip hostile actors if we're not targeting them
			continue;
		}
		UniqueTargetActors.Add(OverlappedActor);
	}

	FGameplayAbilityTargetData_SingleTargetHit* HitLocation{ new FGameplayAbilityTargetData_SingleTargetHit() };
	HitLocation->HitResult.ImpactPoint = GetActorLocation();

	// Target data carries two information for the casting ability: 
	// (0) the actors that are being targeted, and 
	// (1) the location of the target.
	FGameplayAbilityTargetDataHandle TargetDataHandle{
		UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActorArray(UniqueTargetActors.Array(), false)
	};
	TargetDataHandle.Add(HitLocation);

	TargetDataReadyDelegate.Broadcast(TargetDataHandle);
}

void ADkTargetActor_GroundPick::SetTraceRadius(float NewRadius)
{
	TraceRadius = NewRadius;
	DecalComponent->DecalSize = FVector{ NewRadius };
}

void ADkTargetActor_GroundPick::SetTraceDistance(float NewDistance)
{
	TraceDistance = NewDistance;
}

void ADkTargetActor_GroundPick::SetTargetOptions(bool bTargetFriendly, bool bTargetHostile)
{
	bShouldTargetHostileActors = bTargetHostile;
	bShouldTargetFriendlyActors = bTargetFriendly;
}

void ADkTargetActor_GroundPick::SetShouldDrawDebug(bool bShouldDraw)
{
	bDrawDebug = bShouldDraw;
}

void ADkTargetActor_GroundPick::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (PrimaryPC && PrimaryPC->IsLocalPlayerController())
	{
		SetActorLocation(GetTargetPoint());
	}
}

FVector ADkTargetActor_GroundPick::GetTargetPoint() const
{
	if (!PrimaryPC || !PrimaryPC->IsLocalPlayerController())
	{
		return GetActorLocation();
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	PrimaryPC->GetPlayerViewPoint(ViewLocation, ViewRotation);

	FHitResult TraceResult;
	FVector TraceStart = ViewLocation;
	FVector TraceEnd = TraceStart + (ViewRotation.Vector() * TraceDistance);

	GetWorld()->LineTraceSingleByChannel(TraceResult, TraceStart, TraceEnd, ECC_DkTarget);

	// If the initial trace didn't hit anything, we can assume the player is not aiming at the ground
	if (!TraceResult.bBlockingHit)
	{
		// Try tracing downwards from the end point onto the ground
		GetWorld()->LineTraceSingleByChannel(
			TraceResult, 
			TraceEnd, 
			TraceEnd + FVector::DownVector * TNumericLimits<float>::Max(), 
			ECC_DkTarget
		);
	}

	// If the downward trace still didn't hit anything
	if (!TraceResult.bBlockingHit)
	{
		return GetActorLocation();
	}

	if (bDrawDebug)
	{
		DrawDebugSphere(GetWorld(), TraceResult.ImpactPoint, TraceRadius, 32, FColor::Red);
		DrawDebugLine(GetWorld(), TraceStart, TraceResult.ImpactPoint, FColor::Blue);
	}

	return TraceResult.ImpactPoint;
}
