#include "Widgets/DkLobbyEntryWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UDkLobbyEntryWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SessionButton->OnClicked.AddDynamic(this, &UDkLobbyEntryWidget::OnSessionButtonClicked);
}

void UDkLobbyEntryWidget::InitializeLobbyEntry(const FString& SessionName, const FString& SessionIdStr)
{
	SessionNameText->SetText(FText::FromString(SessionName));
	CachedSessionIdStr = SessionIdStr;
}

void UDkLobbyEntryWidget::OnSessionButtonClicked()
{
	OnLobbyEntrySelectedDelegate.Broadcast(CachedSessionIdStr);
}
