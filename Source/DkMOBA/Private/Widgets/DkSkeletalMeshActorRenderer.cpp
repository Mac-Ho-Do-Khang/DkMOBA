#include "Widgets/DkSkeletalMeshActorRenderer.h"
#include "Components/SkeletalMeshComponent.h"

ADkSkeletalMeshActorRenderer::ADkSkeletalMeshActorRenderer()
{
	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->SetupAttachment(GetRootComponent());
	SkeletalMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SkeletalMeshComponent->SetLightingChannels(false /* bChannel0 */, true /* bChannel1 */, false /* bChannel2 */);
}

void ADkSkeletalMeshActorRenderer::BeginPlay()
{
	Super::BeginPlay();

	// Makes the skeletal mesh only visible in scene captures, rendering it to a render target without it being visible in the main scene.
	SkeletalMeshComponent->SetVisibleInSceneCaptureOnly(true);
}

void ADkSkeletalMeshActorRenderer::ConfigureSkeletalMesh(USkeletalMesh* MeshAsset, TSubclassOf<UAnimInstance> AnimBlueprint)
{
	SkeletalMeshComponent->SetSkeletalMesh(MeshAsset);
	SkeletalMeshComponent->SetAnimInstanceClass(AnimBlueprint);
}
