#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkMatchStatWidget.generated.h"

class ADkStormCore;
class UImage;
class UTextBlock;

/**
 * @brief Widget displaying the match progress bar and per-team influence counts.
 *
 * Listens to `ADkStormCore` events to update the progress bar fill amount and
 * team count labels, and handles the end-of-match display update.
 */
UCLASS()
class UDkMatchStatWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

private:

	/** @brief The image representing the progress bar of the match stats. */
	UPROPERTY(meta = (BindWidget))
	UImage* ProgressBarImage;

	/** @brief The text block displaying the minion count of team one. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TeamOneCountText;

	/** @brief The text block displaying the minion count of team two. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TeamTwoCountText;
	
	/** @brief Reference to the StormCore actor to listen for match stat updates. */
	UPROPERTY()
	ADkStormCore* StormCore;

	/** @brief Updates the match stat widget with the current influence counts for both teams. */
	void UpdateMatchStat(int32 TeamOneCount, int32 TeamTwoCount);

	/** @brief Handles the end of the match when a team reaches the goal, updating the widget accordingly. */
	void OnMatchFinished(AActor* FocusedTarget, int32 WinningTeam);
	
	/** @brief Timer handle for updating the progress bar fill amount. */
	FTimerHandle UpdateProgressBarTimerHandle;

	/** @brief Interval at which the progress bar fill amount should be updated. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	float ProgressBarUpdateInterval{ 0.5f };

	/** @brief Name of the material parameter used to control the fill amount of the progress bar. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName ProgressBarFillAmountParameterName{ "Progress" };

	/** @brief Updates the fill amount of the progress bar based on the current match progress. */
	void UpdateProgressBar();


};
