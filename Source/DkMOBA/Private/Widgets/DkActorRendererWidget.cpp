#include "Widgets/DkActorRendererWidget.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Widgets/DkActorRenderer.h"

void UDkActorRendererWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	RenderSizeBox->SetWidthOverride(RenderSize.X);
	RenderSizeBox->SetHeightOverride(RenderSize.Y);
}

void UDkActorRendererWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SpawnRenderActor();
	ConfigureRenderTarget();
	BeginRenderCapture();
}

void UDkActorRendererWidget::BeginDestroy()
{
	StopRenderCapture();

	Super::BeginDestroy();
}

void UDkActorRendererWidget::ConfigureRenderTarget()
{
	if (!GetRenderActor())
	{
		UE_LOG(LogTemp, Warning, TEXT("UDkActorRendererWidget::ConfigureRenderTarget - Render actor is not valid."));
		return;
	}

	RenderTarget = NewObject<UTextureRenderTarget2D>(this);
	RenderTarget->InitAutoFormat((int)RenderSize.X, (int)RenderSize.Y);
	RenderTarget->RenderTargetFormat = ETextureRenderTargetFormat::RTF_RGBA8_SRGB;
	GetRenderActor()->SetRenderedTarget(RenderTarget);

	UMaterialInstanceDynamic* DisplayImageDynamicMaterial{ DisplayImage->GetDynamicMaterial() };
	if (DisplayImageDynamicMaterial)
	{
		DisplayImageDynamicMaterial->SetTextureParameterValue(DisplayImageRenderTargetParamName, RenderTarget);
	}
}

void UDkActorRendererWidget::BeginRenderCapture()
{
	RenderTickInterval = 1.f / (float)RenderRate;

	if (UWorld * World{ GetWorld() })
	{
		World->GetTimerManager().SetTimer(RenderTimerHandle, this, &UDkActorRendererWidget::UpdateRenderCapture, RenderTickInterval, true);
	}
}

void UDkActorRendererWidget::UpdateRenderCapture()
{
	if (GetRenderActor())
	{
		GetRenderActor()->UpdateRender();
	}
}

void UDkActorRendererWidget::StopRenderCapture()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RenderTimerHandle);
	}
}
