#include "Character/DkCharacterBase.h"

#include "Components/SkeletalMeshComponent.h"
#include "GAS/DkAbilitySystemComponent.h"
#include "GAS/DkAttributeSet.h"

ADkCharacterBase::ADkCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Disable collision for the character's mesh to prevent unintended interactions
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Initialize the ability system component and attribute set for this character
	DkAbilitySystemComponent = CreateDefaultSubobject<UDkAbilitySystemComponent>(TEXT("DkAbilitySystemComponent"));
	DkAttributeSet = CreateDefaultSubobject<UDkAttributeSet>(TEXT("DkAttributeSet"));
}

void ADkCharacterBase::Init_ServerSide()
{
	// Initialize the ability system component with the character as both the owner and avatar
	DkAbilitySystemComponent->InitAbilityActorInfo(this, this);

	// Apply the initial gameplay effects to set up the character's attributes and passive effects
	DkAbilitySystemComponent->ApplyInitialEffects();
}

void ADkCharacterBase::Init_ClientSide()
{
	// Initialize the ability system component with the character as both the owner and avatar
	DkAbilitySystemComponent->InitAbilityActorInfo(this, this);
}

void ADkCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADkCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

UAbilitySystemComponent* ADkCharacterBase::GetAbilitySystemComponent() const
{
	return DkAbilitySystemComponent;
}
