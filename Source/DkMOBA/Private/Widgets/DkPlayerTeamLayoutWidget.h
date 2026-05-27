#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Player/DkPlayerInformationTypes.h"

#include "DkPlayerTeamLayoutWidget.generated.h"

class UDkPlayerTeamSlotWidget;
class UHorizontalBox;

/**
 * @brief Team layout widget that builds and updates player-slot rows for both teams.
 */
UCLASS()
class UDkPlayerTeamLayoutWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	void UpdatePlayerSelection(const TArray<FDkPlayerSelectionInformation>& PlayerSelectionArray);

private:

	/** @brief The widget class for each player slot in the team layout. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	TSubclassOf<UDkPlayerTeamSlotWidget> PlayerTeamSlotWidgetClass;

	/** @brief The padding to apply to each player slot widget in the team layout. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	float PlayerSlotWidgetPadding{ 5.f };

	/** @brief The horizontal box that contains the player slot widgets for team one. */
	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* TeamOneLayoutBox;

	/** @brief The horizontal box that contains the player slot widgets for team two. */
	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* TeamTwoLayoutBox;

	/** @brief The player slot widgets for both teams. */
	UPROPERTY()
	TArray<UDkPlayerTeamSlotWidget*> TeamSlotWidgets;

};
