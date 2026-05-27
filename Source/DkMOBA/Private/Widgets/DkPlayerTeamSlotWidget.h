#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DkPlayerTeamSlotWidget.generated.h"

class UDkPrimaryDA_CharacterDefinition;
class UImage;
class UTextBlock;
class UWidgetAnimation;

/**
 * @brief Team-slot widget that shows player name and selected hero icon with hover-state feedback.
 */
UCLASS()
class UDkPlayerTeamSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:

	virtual void NativeConstruct() override;

	virtual void NativeOnMouseEnter(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;

	virtual void NativeOnMouseLeave(const FPointerEvent& MouseEvent) override;

	void UpdateSlot(const FString& PlayerNameString, const UDkPrimaryDA_CharacterDefinition* CharacterDefinition);

private:

	/** @brief The animation that plays when the player hovers over the team slot. */
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	UWidgetAnimation* HoverAnimation;

	/** @brief The selected character icon of the player. */
	UPROPERTY(meta = (BindWidget))
	UImage* PlayerCharacterIcon;

	/** @brief The name of the player. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* PlayerName;

	/** @brief The name of the material parameter used to set the character icon. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName CharacterIconMaterialParameterName{ "Icon" };

	/** @brief The name of the material parameter used to set the empty state of the character icon. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName CharacterEmptyMaterialParameterName{ "Empty" };

	/** @brief The cached name of the player. */
	FString CachedPlayerNameString;

	/** @brief The cached name of the character selected by the player. */
	FString CachedPlayerCharacterNameString;

	/** @brief Updates the name text to display either the player's name or the character's name based on hover state. */
	void UpdateNameText();

};
