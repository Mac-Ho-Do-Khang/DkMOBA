#include "Widgets/DkActorRenderer.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SceneComponent.h"

ADkActorRenderer::ADkActorRenderer()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRootComponent"));
	SetRootComponent(SceneRootComponent);

	SceneCaptureComponent = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("SceneCaptureComponent"));
	SceneCaptureComponent->SetupAttachment(SceneRootComponent);

	SceneCaptureComponent->bCaptureEveryFrame = false;
	SceneCaptureComponent->FOVAngle = 30.0f;
}

void ADkActorRenderer::SetRenderedTarget(UTextureRenderTarget2D* RenderTarget)
{
	SceneCaptureComponent->TextureTarget = RenderTarget;
}

void ADkActorRenderer::UpdateRender()
{
	if (IsValid(SceneCaptureComponent))
	{
		SceneCaptureComponent->CaptureScene();
	}
}

void ADkActorRenderer::BeginPlay()
{
	Super::BeginPlay();
	
	SceneCaptureComponent->ShowOnlyActorComponents(this);

	/// @note Move the actor far away to prevent it from being visible in the main scene, 
	/// while still allowing it to be captured by the scene capture component.
	SetActorLocation(FVector{ 0.f, 0.f, 100000.f }); 
}
