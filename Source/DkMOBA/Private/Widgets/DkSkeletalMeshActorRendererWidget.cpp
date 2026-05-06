#include "Widgets/DkSkeletalMeshActorRendererWidget.h"
#include "Components/SceneCaptureComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "GameFramework/Character.h"
#include "Widgets/DkRenderActorTargetInterface.h"
#include "Widgets/DkSkeletalMeshActorRenderer.h"

void UDkSkeletalMeshActorRendererWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ACharacter* PlayerCharacter{ GetOwningPlayerPawn<ACharacter>() };
	IDkRenderActorTargetInterface* PlayerCharacterRenderTargetInterface{ Cast<IDkRenderActorTargetInterface>(PlayerCharacter) };

	if (PlayerCharacter && SkeletalMeshRenderActor)
	{
		SkeletalMeshRenderActor->ConfigureSkeletalMesh(
			PlayerCharacter->GetMesh()->GetSkeletalMeshAsset(), PlayerCharacter->GetMesh()->GetAnimClass()
		);

		USceneCaptureComponent2D* SceneCapture{ SkeletalMeshRenderActor->GetSceneCaptureComponent() };

		if (PlayerCharacterRenderTargetInterface && SceneCapture)
		{
			SceneCapture->SetRelativeLocation(PlayerCharacterRenderTargetInterface->GetCaptureLocalPosition());
			SceneCapture->SetRelativeRotation(PlayerCharacterRenderTargetInterface->GetCaptureLocalRotation());
		}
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
