#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DkActorRenderer.generated.h"

class USceneComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;

/**
 * @brief Actor that captures its surroundings into a render target using a Scene Capture Component.
 *
 * Used as the backend renderer for `UDkActorRendererWidget` to display live actor
 * previews inside the UI.
 */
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
	USceneComponent* SceneRootComponent;

	/** @brief The scene capture component used to render the actor. */
	UPROPERTY(EditDefaultsOnly, Category = "Renderer")
	USceneCaptureComponent2D* SceneCaptureComponent;

};
