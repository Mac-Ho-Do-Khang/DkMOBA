#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkActorRendererWidget.generated.h"

class ADkActorRenderer;
class UImage;
class USizeBox;

/**
 * @brief Abstract widget that manages a world-space render actor and displays its output in a UI image.
 *
 * Handles render-target creation, material setup, and timed capture updates.
 * Subclasses must implement `SpawnRenderActor` and `GetRenderActor` to provide
 * the specific render actor type.
 */
UCLASS(Abstract)
class UDkActorRendererWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	virtual void NativePreConstruct() override;

	virtual void NativeConstruct() override;

	virtual void BeginDestroy() override;

	/** @brief Spawns the render target and sets it up for rendering the actor. */
	virtual void SpawnRenderActor() PURE_VIRTUAL(UDkActorRendererWidget::SpawnRenderActor, );

	/** @brief Retrieves the render target that will be used to render the actor. */
	virtual ADkActorRenderer* GetRenderActor() const PURE_VIRTUAL(UDkActorRendererWidget::GetRenderActor, return nullptr;);

private:

	/** @brief The image widget that will display the rendered actor. */
	UPROPERTY(meta = (BindWidget))
	UImage* DisplayImage;
	
	/** @brief The size box that will control the size of the rendered actor. */
	UPROPERTY(meta = (BindWidget))
	USizeBox* RenderSizeBox;

	/** @brief The name of the parameter in the material that will be used to set the render target. */
	UPROPERTY(EditDefaultsOnly, Category = "Render Actor")
	FName DisplayImageRenderTargetParamName{ "RenderTarget" };

	/** @brief The size of the rendered actor in the widget. */
	UPROPERTY(EditDefaultsOnly, Category = "Render Actor")
	FVector2D RenderSize;

	/** @brief The rate at which the actor will be rendered in the widget. */
	UPROPERTY(EditDefaultsOnly, Category = "Render Actor")
	float RenderRate{ 24.f };

	/** @brief The interval at which the actor will be rendered in the widget. */
	float RenderTickInterval;

	/** @brief The timer handle for the render timer. */
	FTimerHandle RenderTimerHandle;

	/** @brief The render target that will be used to render the actor. */
	UPROPERTY()
	UTextureRenderTarget2D* RenderTarget;

	/** @brief Configures the render target and sets it to the material parameter of the display image. */
	void ConfigureRenderTarget();

	/** @brief Starts the timer to update the render target at the specified render rate. */
	void BeginRenderCapture();

	/** @brief Updates the render target by calling the update function on the render target actor. */
	void UpdateRenderCapture();

	/** @brief Stops the timer that updates the render target. */
	void StopRenderCapture();

};
