#include "Widgets/DkMatchStatWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Framework/DkStormCore.h"
#include "Kismet/GameplayStatics.h"

void UDkMatchStatWidget::NativeConstruct()
{
	Super::NativeConstruct();

	StormCore = Cast<ADkStormCore>(UGameplayStatics::GetActorOfClass(GetWorld(), ADkStormCore::StaticClass()));
	if (StormCore)
	{
		StormCore->OnTeamInfluencerCountChanged.AddUObject(this, &UDkMatchStatWidget::UpdateMatchStat);
		StormCore->OnGoalReached.AddUObject(this, &UDkMatchStatWidget::OnMatchFinished);
		GetWorld()->GetTimerManager().SetTimer(
			UpdateProgressBarTimerHandle,
			this,
			&UDkMatchStatWidget::UpdateProgressBar,
			ProgressBarUpdateInterval,
			true
		);
	}
}

void UDkMatchStatWidget::UpdateMatchStat(int32 TeamOneCount, int32 TeamTwoCount)
{
	TeamOneCountText->SetText(FText::AsNumber(TeamOneCount));
	TeamTwoCountText->SetText(FText::AsNumber(TeamTwoCount));
}

void UDkMatchStatWidget::OnMatchFinished(AActor* FocusedTarget, int32 WinningTeam)
{
	GetWorld()->GetTimerManager().ClearTimer(UpdateProgressBarTimerHandle);
	float Progress = WinningTeam == 1 ? 1.f : 0.f;
	ProgressBarImage->GetDynamicMaterial()->SetScalarParameterValue(ProgressBarFillAmountParameterName, Progress);
}

void UDkMatchStatWidget::UpdateProgressBar()
{
	if (StormCore)
	{
		float CurrentProgress{ StormCore->GetProgress() };
		ProgressBarImage->GetDynamicMaterial()->SetScalarParameterValue(ProgressBarFillAmountParameterName, CurrentProgress);
	}
}
