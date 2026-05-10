#include "Character/DkPrimaryDA_CharacterDefinition.h"
#include "Character/DkCharacterBase.h"

FPrimaryAssetId UDkPrimaryDA_CharacterDefinition::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(GetCharacterDefinitionAssetType(), GetFName());
}

FPrimaryAssetType UDkPrimaryDA_CharacterDefinition::GetCharacterDefinitionAssetType()
{
	return FPrimaryAssetType("CharacterDefinition");
}

FString UDkPrimaryDA_CharacterDefinition::GetCharacterDisplayName() const
{
	return CharacterName;
}

UTexture2D* UDkPrimaryDA_CharacterDefinition::LoadCharacterIcon() const
{
	CharacterIcon.LoadSynchronous();

	if (CharacterIcon.IsValid())
	{
		return CharacterIcon.Get();
	}

	return nullptr;
}

TSubclassOf<ADkCharacterBase> UDkPrimaryDA_CharacterDefinition::LoadCharacterClass() const
{
	CharacterClass.LoadSynchronous();

	if (CharacterClass.IsValid())
	{
		return CharacterClass.Get();
	}

	return TSubclassOf<ADkCharacterBase>{};
}

TSubclassOf<UAnimInstance> UDkPrimaryDA_CharacterDefinition::LoadCharacterDisplayAnimBPClass() const
{
	CharacterDisplayAnimBPClass.LoadSynchronous();

	if (CharacterDisplayAnimBPClass.IsValid())
	{
		return CharacterDisplayAnimBPClass.Get();
	}

	return TSubclassOf<UAnimInstance>{};
}

USkeletalMesh* UDkPrimaryDA_CharacterDefinition::LoadCharacterDisplayMesh() const
{
	TSubclassOf<ADkCharacterBase> LoadedCharacterClass{ LoadCharacterClass() };
	if (!LoadedCharacterClass)
	{
		return nullptr;
	}

	ACharacter* DefaultCharacterObject{ Cast<ACharacter>(LoadedCharacterClass->GetDefaultObject()) };
	if (!DefaultCharacterObject)
	{
		return nullptr;
	}

	return DefaultCharacterObject->GetMesh()->GetSkeletalMeshAsset();
}

const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>* UDkPrimaryDA_CharacterDefinition::GetDisplayedAbilities() const
{
	TSubclassOf<ADkCharacterBase> LoadedCharacterClass{ LoadCharacterClass() };
	if (!LoadedCharacterClass)
	{
		return nullptr;
	}

	ADkCharacterBase* DkCharacter{ Cast<ADkCharacterBase>(LoadedCharacterClass->GetDefaultObject()) };
	if (!DkCharacter)
	{
		return nullptr;
	}

	return &(DkCharacter->GetActiveAbilitiesBindings());
}
