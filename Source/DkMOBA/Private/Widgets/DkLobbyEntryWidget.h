#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkLobbyEntryWidget.generated.h"

class UButton;
class UTextBlock;

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnLobbyEntrySelectedDelegate, const FString& /*SessionId*/);

/**
 * @brief Main-menu lobby list entry widget that exposes session selection via a clickable row.
 */
UCLASS()
class UDkLobbyEntryWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	FDkOnLobbyEntrySelectedDelegate OnLobbyEntrySelectedDelegate;

	virtual void NativeConstruct() override;

	void InitializeLobbyEntry(const FString& SessionName, const FString& SessionIdStr);

	/** @brief Gets the cached session ID associated with this lobby entry */
	FString GetCachedSessionIdStr() const { return CachedSessionIdStr; }

private:
	
	/** @brief The text block to display the session name */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SessionNameText;
	
	/** @brief The button to select the session */
	UPROPERTY(meta = (BindWidget))
	UButton* SessionButton;

	/** @brief The session ID associated with this lobby entry */
	FString CachedSessionIdStr;

	/** @brief Handler for when the session button is clicked */
	UFUNCTION()
	void OnSessionButtonClicked();

};
