#include "Character/DkCharacterBase.h"

#include "Components/SkeletalMeshComponent.h"

ADkCharacterBase::ADkCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ADkCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADkCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
