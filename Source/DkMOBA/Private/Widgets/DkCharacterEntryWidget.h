#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"

#include "DkCharacterEntryWidget.generated.h"

class UDkPrimaryDA_CharacterDefinition;
class UTextBlock;
class UImage;

/**
 * @brief List-entry widget representing one selectable hero entry in the lobby character list.
 */
UCLASS()
class UDkCharacterEntryWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	
public:

	/** @brief Gets the character definition associated with this widget, which contains information about the character being displayed. */
	const UDkPrimaryDA_CharacterDefinition* GetCharacterDefinition() const { return CharacterDefinition; }

	/** @brief Handles when a new list item object is set for this widget. */
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

	/** @brief Sets the visual state of the widget to indicate whether the character is currently selected or not. */
	void SetSelected(bool bIsSelected);

private:

	/** @brief The image widget for displaying the character's portrait icon. */
	UPROPERTY(meta = (BindWidget))
	UImage* CharacterIcon;

	/** @brief The text block widget for displaying the character's name. */
	UPROPERTY(meta = (BindWidget))
	UTextBlock* CharacterNameText;

	/** @brief The name of the material parameter for setting the character icon texture. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName CharacterIconTextureParameterName{ "IconTexture" };

	/** @brief The name of the material parameter for setting the character icon saturation. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	FName CharacterIconSaturationParameterName{ "IconSaturation" };

	/** @brief The character definition data asset associated with this widget, which contains information about the character to be displayed. */
	UPROPERTY()
	const UDkPrimaryDA_CharacterDefinition* CharacterDefinition;

};
