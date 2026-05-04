#pragma once

#include "CoreMinimal.h"
#include "Widgets/DkActorRenderer.h"
#include "DkSkeletalMeshActorRenderer.generated.h"

class USkeletalMeshComponent;

/**
 * 
 */
UCLASS()
class ADkSkeletalMeshActorRenderer : public ADkActorRenderer
{
	GENERATED_BODY()

public:

	ADkSkeletalMeshActorRenderer();

	virtual void BeginPlay() override;

	/** @brief Configures the skeletal mesh to be rendered by this actor. */
	void ConfigureSkeletalMesh(USkeletalMesh* MeshAsset, TSubclassOf<UAnimInstance> AnimBlueprint);

private:

	/** @brief The skeletal mesh component used to render the skeletal mesh. */
	UPROPERTY(VisibleAnywhere, Category = "Skeletal Mesh Renderer")
	TObjectPtr<USkeletalMeshComponent> SkeletalMeshComponent;
	
};
