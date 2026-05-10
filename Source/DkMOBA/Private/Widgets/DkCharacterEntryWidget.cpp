#include "Widgets/DkCharacterEntryWidget.h"
#include "Character/DkPrimaryDA_CharacterDefinition.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UDkCharacterEntryWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	CharacterDefinition = Cast<UDkPrimaryDA_CharacterDefinition>(ListItemObject);
	if (CharacterDefinition)
	{
		CharacterIcon->GetDynamicMaterial()->SetTextureParameterValue(
			CharacterIconTextureParameterName, CharacterDefinition->LoadCharacterIcon()
		);
		CharacterNameText->SetText(FText::FromString(CharacterDefinition->GetCharacterDisplayName()));
	}
}

void UDkCharacterEntryWidget::SetSelected(bool bIsSelected)
{
	CharacterIcon->GetDynamicMaterial()->SetScalarParameterValue(
		CharacterIconSaturationParameterName, bIsSelected ? 0.f : 1.f
	);
}