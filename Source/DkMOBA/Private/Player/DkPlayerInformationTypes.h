#pragma once

#include "CoreMinimal.h"
#include "DkPlayerInformationTypes.generated.h"

class APlayerState;
class UDkPrimaryDA_CharacterDefinition;

/**
 * @brief Replicated player-selection payload storing slot, identity, and chosen character definition.
 */
USTRUCT()
struct FDkPlayerSelectionInformation
{
	GENERATED_BODY()

public:

	FDkPlayerSelectionInformation();
	FDkPlayerSelectionInformation(uint8 InSlot, const APlayerState* InPlayerState);

	/** @brief Returns the invalid slot value. */
	static uint8 GetInvalidSlot() { return uint8{ 255 }; }

	/** @brief Sets the player slot. */
	void SetPlayerSlot(uint8 InSlot) { PlayerSlot = InSlot; }

	/** @brief Returns the player slot. */
	uint8 GetPlayerSlot() const { return PlayerSlot; }

	/** @brief Returns the player id. */
	FUniqueNetIdRepl GetPlayerId() const { return PlayerId; }

	/** @brief Returns the player name. */
	FString GetPlayerName() const { return PlayerName; }

	/** @brief Returns the character definition selected by the player. */
	const UDkPrimaryDA_CharacterDefinition* GetCharacterDefinition() const { return CharacterDefinition; }

	/** @brief Sets the character definition selected by the player. */
	void SetCharacterDefinition(const UDkPrimaryDA_CharacterDefinition* InCharacterDefinition) { CharacterDefinition = InCharacterDefinition; }

	/** @brief Returns true if the player information is valid. */
	bool IsValid() const;

	/** @brief Returns true if the player information is for the given player state. */
	bool IsForPlayer(const APlayerState* InPlayerState) const;

private:

	/** @brief The player slot assigned to the player. */
	UPROPERTY()
	uint8 PlayerSlot;

	/** @brief The unique net id of the player. */
	UPROPERTY()
	FUniqueNetIdRepl PlayerId;

	/** @brief The name of the player. */
	UPROPERTY()
	FString PlayerName;

	/** @brief The character definition selected by the player. */
	UPROPERTY()
	const UDkPrimaryDA_CharacterDefinition* CharacterDefinition;

};