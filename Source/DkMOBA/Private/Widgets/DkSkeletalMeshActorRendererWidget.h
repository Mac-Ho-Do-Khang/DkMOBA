// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/DkActorRendererWidget.h"
#include "DkSkeletalMeshActorRendererWidget.generated.h"

class ADkSkeletalMeshActorRenderer;

/**
 * @brief Widget that spawns and manages a `ADkSkeletalMeshActorRenderer` to display
 * a skeletal mesh inside the UI.
 */
UCLASS()
class UDkSkeletalMeshActorRendererWidget : public UDkActorRendererWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

private:

	/** @brief The class of the skeletal mesh actor renderer that will be spawned to render the skeletal mesh. */
	UPROPERTY(EditDefaultsOnly, Category = "Skeletal Mesh Renderer")
	TSubclassOf<ADkSkeletalMeshActorRenderer> SkeletalMeshRenderActorClass;

	/** @brief The instance of the skeletal mesh actor renderer that will be spawned to render the skeletal mesh. */
	UPROPERTY()
	ADkSkeletalMeshActorRenderer* SkeletalMeshRenderActor;

	virtual void SpawnRenderActor() override;

	virtual ADkActorRenderer* GetRenderActor() const override;

};
