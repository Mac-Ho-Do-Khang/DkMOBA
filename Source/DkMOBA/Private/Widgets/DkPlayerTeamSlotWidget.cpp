#include "Widgets/DkPlayerTeamSlotWidget.h"
#include "Character/DkPrimaryDA_CharacterDefinition.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UDkPlayerTeamSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PlayerCharacterIcon->GetDynamicMaterial()->SetScalarParameterValue(CharacterEmptyMaterialParameterName, 1.0f);
	CachedPlayerCharacterNameString = FString{};
}

void UDkPlayerTeamSlotWidget::NativeOnMouseEnter(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	Super::NativeOnMouseEnter(MyGeometry, MouseEvent);

	PlayerName->SetText(FText::FromString(CachedPlayerCharacterNameString));
	PlayAnimationForward(HoverAnimation);
}

void UDkPlayerTeamSlotWidget::NativeOnMouseLeave(const FPointerEvent& MouseEvent)
{
	Super::NativeOnMouseLeave(MouseEvent);

	PlayerName->SetText(FText::FromString(CachedPlayerNameString));
	PlayAnimationReverse(HoverAnimation);
}

void UDkPlayerTeamSlotWidget::UpdateSlot(const FString& PlayerNameString, const UDkPrimaryDA_CharacterDefinition* CharacterDefinition)
{
	CachedPlayerNameString = PlayerNameString;

	if (CharacterDefinition)
	{
		PlayerCharacterIcon->GetDynamicMaterial()->SetTextureParameterValue(
			CharacterIconMaterialParameterName, CharacterDefinition->LoadCharacterIcon()
		);
		PlayerCharacterIcon->GetDynamicMaterial()->SetScalarParameterValue(
			CharacterEmptyMaterialParameterName, 0.0f
		);
		CachedPlayerCharacterNameString = CharacterDefinition->GetCharacterDisplayName();
	}
	else
	{
		PlayerCharacterIcon->GetDynamicMaterial()->SetScalarParameterValue(CharacterEmptyMaterialParameterName, 1.0f);
		CachedPlayerCharacterNameString = FString{};
	}

	UpdateNameText();
}

void UDkPlayerTeamSlotWidget::UpdateNameText()
{
	if (IsHovered())
	{
		PlayerName->SetText(FText::FromString(CachedPlayerCharacterNameString));
	}
	else
	{
		PlayerName->SetText(FText::FromString(CachedPlayerNameString));
	}
}
