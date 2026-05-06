#include "Widgets/DkCrosshairWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "GAS/DkAbilitySystemStatics.h"
#include "Blueprint/WidgetLayoutLibrary.h"

void UDkCrosshairWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CrosshairImage->SetVisibility(ESlateVisibility::Hidden);

	UAbilitySystemComponent* OwnerAbilitySystemComponent{ UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn()) };
	if (OwnerAbilitySystemComponent)
	{
		OwnerAbilitySystemComponent->RegisterGameplayTagEvent(UDkAbilitySystemStatics::GetStatusAimingCrosshairTag())
			.AddUObject(this, &UDkCrosshairWidget::OnAimingCrosshairStatusChanged);
		OwnerAbilitySystemComponent->GenericGameplayEventCallbacks.Add(UDkAbilitySystemStatics::GetAbilityTargetUpdatedTag())
			.AddUObject(this, &UDkCrosshairWidget::OnTargetUpdated);
	}

	CrosshairPanelSlot = Cast<UCanvasPanelSlot>(Slot);
	if (!CrosshairPanelSlot)
	{
		UE_LOG(LogTemp, Error, TEXT("Crosshair image is not in a canvas panel slot!"));
	}

	CachedPlayerController = GetOwningPlayer();
}

void UDkCrosshairWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (CrosshairImage->Visibility == ESlateVisibility::Visible && CachedPlayerController)
	{
		UpdateCrosshairPosition();
	}
}

void UDkCrosshairWidget::OnAimingCrosshairStatusChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	CrosshairImage->SetVisibility(NewCount > 0 ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}

void UDkCrosshairWidget::UpdateCrosshairPosition()
{
	if (!CrosshairPanelSlot || !CachedPlayerController)
	{
		return;
	}

	float ViewportScale{ UWidgetLayoutLibrary::GetViewportScale(this) };
	int32 ViewportSizeX, ViewportSizeY;
	CachedPlayerController->GetViewportSize(ViewportSizeX, ViewportSizeY);

	if (!AimTargetActor)
	{
		// If no target is detected, position the crosshair at the center of the screen
		FVector2D ViewportSize{ FVector2D{(float)ViewportSizeX, (float)ViewportSizeY} };
		CrosshairPanelSlot->SetPosition(ViewportSize * 0.5f / ViewportScale);
	}
	else
	{
		// If a target is detected, project its world location to screen space and position the crosshair accordingly
		FVector2D TargetScreenPosition;
		CachedPlayerController->ProjectWorldLocationToScreen(AimTargetActor->GetActorLocation(), TargetScreenPosition);
		
		if (TargetScreenPosition.X >= 0 && TargetScreenPosition.X <= ViewportSizeX &&
			TargetScreenPosition.Y >= 0 && TargetScreenPosition.Y <= ViewportSizeY)
		{
			CrosshairPanelSlot->SetPosition(TargetScreenPosition / ViewportScale);
		}
	}
}

void UDkCrosshairWidget::OnTargetUpdated(const FGameplayEventData* EventData)
{
	AimTargetActor = EventData->Target;
	CrosshairImage->SetColorAndOpacity(AimTargetActor ? TargetDetectedColor : NoTargetDetectedColor);
}
