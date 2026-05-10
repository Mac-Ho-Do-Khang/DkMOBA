#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GAS/DkGameplayAbilityTypes.h"

#include "DkPrimaryDA_CharacterDefinition.generated.h"

class ADkCharacterBase;
class UGameplayAbility;
class USkeletalMesh;

/**
 * @brief Primary Data Asset representing information about a playable character in the game.
 * 
 * These information is used for displaying the character in the lobby and hero selection screen.
 *
 * @note Need to configurate an entry of this class in: Project Settings -> Game - Asset Manager -> Asset Manager -> Add an entry:
 * - Primary Asset Type: the string returned from `GetCharacterDefinitionAssetType()`
 * - Directories[0]: "/Game/Characters/CharacterDefinitions" (where the subclassed primary data assets are placed)
 * - Rules -> Cook Rule: Always Cook
 *
 * As a result, within `DefaultGame.ini`, there should be an entry like:
 * @code
 *	[/Script/Engine.AssetManagerSettings]
 *		...
 *		+PrimaryAssetTypesToScan=(PrimaryAssetType="CharacterDefinition",AssetBaseClass="/Script/DkMOBA.DkPrimaryDA_CharacterDefinition",bHasBlueprintClasses=False,bIsEditorOnly=False,Directories=((Path="/Game/Characters/CharacterDefinitions")),SpecificAssets=,Rules=(Priority=-1,ChunkId=-1,bApplyRecursively=True,CookRule=AlwaysCook))
 *		...
 * @endcode
 */
UCLASS()
class UDkPrimaryDA_CharacterDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:

	/** @brief Gets the primary asset ID for this character definition, which is then used for identification purposes. */
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;

	/** @brief Returns the primary asset string type for character definitions. */
	static FPrimaryAssetType GetCharacterDefinitionAssetType();

	/** @brief Gets the character's display name. */
	FString GetCharacterDisplayName() const;

	/** @brief Gets the character's portrait icon. */
	UTexture2D* LoadCharacterIcon() const;

	/** @brief Gets the character class. */
	TSubclassOf<ADkCharacterBase> LoadCharacterClass() const;

	/** @brief Gets the animation blueprint class for the character's display. */
	TSubclassOf<UAnimInstance> LoadCharacterDisplayAnimBPClass() const;

	/** @brief Loads the skeletal mesh used for the character's display. */
	USkeletalMesh* LoadCharacterDisplayMesh() const;

	/** @brief Gets the map of ability input IDs to their corresponding gameplay ability classes that are currently being displayed. */
	const TMap<EDkAbilityInputID, TSubclassOf<UGameplayAbility>>* GetDisplayedAbilities() const;

private:

	/** @brief The name of the character. */
	UPROPERTY(EditDefaultsOnly, Category = "Character Definition")
	FString CharacterName;

	/** @brief The portrait image of the character. */
	UPROPERTY(EditDefaultsOnly, Category = "Character Definition")
	TSoftObjectPtr<UTexture2D> CharacterIcon;

	/** @brief The class of the character. */
	UPROPERTY(EditDefaultsOnly, Category = "Character Definition")
	TSoftClassPtr<ADkCharacterBase> CharacterClass;

	/** @brief The animation blueprint class for the character's display. */
	UPROPERTY(EditDefaultsOnly, Category = "Character Definition")
	TSoftClassPtr<UAnimInstance> CharacterDisplayAnimBPClass;

};
