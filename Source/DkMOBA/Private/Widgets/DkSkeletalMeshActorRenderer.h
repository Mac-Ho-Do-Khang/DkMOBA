#pragma once

#include "CoreMinimal.h"
#include "Widgets/DkActorRenderer.h"
#include "DkSkeletalMeshActorRenderer.generated.h"

class USkeletalMeshComponent;

/**
 * @brief Specialization of `ADkActorRenderer` that renders a configurable skeletal mesh
 * with an animation blueprint.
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
	USkeletalMeshComponent* SkeletalMeshComponent;
	
};
