#include "Widgets/DkCharacterDisplay.h"
#include "Camera/CameraComponent.h"
#include "Character/DkPrimaryDA_CharacterDefinition.h"
#include "Components/SkeletalMeshComponent.h"

ADkCharacterDisplay::ADkCharacterDisplay()
{
	PrimaryActorTick.bCanEverTick = true;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent")));
	MeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(GetRootComponent());
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(GetRootComponent());
}

void ADkCharacterDisplay::ConfigureWithCharacterDefinition(const UDkPrimaryDA_CharacterDefinition* CharacterDefinition)
{
	if (!CharacterDefinition)
	{
		return;
	}

	MeshComponent->SetSkeletalMesh(CharacterDefinition->LoadCharacterDisplayMesh());
	MeshComponent->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	MeshComponent->SetAnimClass(CharacterDefinition->LoadCharacterDisplayAnimBPClass());
}
