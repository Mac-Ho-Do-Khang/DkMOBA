#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DkActorRenderer.generated.h"

class USceneComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;

UCLASS()
class ADkActorRenderer : public AActor
{
	GENERATED_BODY()
	
public:	

	ADkActorRenderer();

	/** @brief Sets the render target for the scene capture component. */
	void SetRenderedTarget(UTextureRenderTarget2D* RenderTarget);

	/** @brief Updates the rendering of the actor. */
	void UpdateRender();

	/** @brief Gets the scene capture component used for rendering. */
	USceneCaptureComponent2D* GetSceneCaptureComponent() const { return SceneCaptureComponent; }

protected:

	virtual void BeginPlay() override;

private:	

	/** @brief The root component of the actor renderer. */
	UPROPERTY(EditDefaultsOnly, Category = "Renderer")
	TObjectPtr<USceneComponent> SceneRootComponent;

	/** @brief The scene capture component used to render the actor. */
	UPROPERTY(EditDefaultsOnly, Category = "Renderer")
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComponent;

};
