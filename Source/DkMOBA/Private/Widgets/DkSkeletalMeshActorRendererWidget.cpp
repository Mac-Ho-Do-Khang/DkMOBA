#include "Widgets/DkSkeletalMeshActorRendererWidget.h"
#include "GameFramework/Character.h"
#include "Widgets/DkSkeletalMeshActorRenderer.h"

void UDkSkeletalMeshActorRendererWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ACharacter* PlayerCharacter{ GetOwningPlayerPawn<ACharacter>() };
	if (PlayerCharacter && SkeletalMeshRenderActor)
	{
		SkeletalMeshRenderActor->ConfigureSkeletalMesh(
			PlayerCharacter->GetMesh()->GetSkeletalMeshAsset(), PlayerCharacter->GetMesh()->GetAnimClass()
		);
	}
}

void UDkSkeletalMeshActorRendererWidget::SpawnRenderActor()
{
	if (!SkeletalMeshRenderActorClass)
	{
		return;
	}

	UWorld* World{ GetWorld() };
	if (!World)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	SkeletalMeshRenderActor = World->SpawnActor<ADkSkeletalMeshActorRenderer>(SkeletalMeshRenderActorClass, SpawnParams);
}

ADkActorRenderer* UDkSkeletalMeshActorRendererWidget::GetRenderActor() const
{
	return SkeletalMeshRenderActor;
}
