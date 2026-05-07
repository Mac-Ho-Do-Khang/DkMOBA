#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"

#include "DkCrosshairWidget.generated.h"

class UCanvasPanelSlot;
class UImage;
struct FGameplayEventData;

/**
 * @brief Widget that displays and positions an aiming crosshair based on the player's current aim target.
 *
 * Changes color to indicate whether a hostile target is under the crosshair, and
 * projects the aim target's screen position each tick to keep the crosshair aligned.
 */
UCLASS()
class UDkCrosshairWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:

	/** @brief The image widget representing the aiming crosshair, which will be shown or hidden based on the aiming status. */
	UPROPERTY(meta = (BindWidget))
	UImage* CrosshairImage;

	/** @brief Cached reference to the canvas panel slot of the crosshair image, used for updating its position. */
	UPROPERTY()
	UCanvasPanelSlot* CrosshairPanelSlot;
	
	/** @brief Colors for the crosshair when a target is detected, used to provide visual feedback to the player. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FLinearColor TargetDetectedColor{ FColor::Red };

	/** @brief Colors for the crosshair when no target is detected, used to provide visual feedback to the player. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FLinearColor NoTargetDetectedColor{ FColor::White };

	/** 
	 * @brief Cached reference to the player controller, used for getting the viewport size to position the 
	 * crosshair at the center of the screen. 
	 */
	UPROPERTY()
	APlayerController* CachedPlayerController;

	/** @brief Cached reference to the current aim target actor, used for updating the position of the crosshair image. */
	UPROPERTY()
	const AActor* AimTargetActor;

	/** @brief Callback for when the aiming crosshair status changes, to update the visibility of the crosshair image accordingly. */
	void OnAimingCrosshairStatusChanged(const FGameplayTag CallbackTag, int32 NewCount);

	/** @brief Updates the position of the crosshair image on the viewport. */
	void UpdateCrosshairPosition();

	/** @brief Callback for when the aim target is updated, to update the position of the crosshair image accordingly. */
	void OnTargetUpdated(const FGameplayEventData* EventData);

};
