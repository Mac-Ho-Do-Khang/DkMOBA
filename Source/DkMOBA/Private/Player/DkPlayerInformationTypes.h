#pragma once

#include "CoreMinimal.h"
#include "DkPlayerInformationTypes.generated.h"

USTRUCT()
struct FDkPlayerSelectionInformation
{
	GENERATED_BODY()

public:

	FDkPlayerSelectionInformation();
	FDkPlayerSelectionInformation(uint8 InSlot, const APlayerState* InPlayerState);

	/** @brief Returns the invalid slot value. */
	static uint8 GetInvalidSlot() { return 255; }

	/** @brief Sets the player slot. */
	void SetPlayerSlot(uint8 InSlot) { PlayerSlot = InSlot; }

	/** @brief Returns the player slot. */
	uint8 GetPlayerSlot() const { return PlayerSlot; }

	/** @brief Returns the player id. */
	FUniqueNetIdRepl GetPlayerId() const { return PlayerId; }

	/** @brief Returns the player name. */
	FString GetPlayerName() const { return PlayerName; }

	/** @brief Returns true if the player information is valid. */
	bool IsValid() const;

	/** @brief Returns true if the player information is for the given player state. */
	bool IsForPlayer(const APlayerState* InPlayerState) const;

private:

	UPROPERTY()
	uint8 PlayerSlot;

	UPROPERTY()
	FUniqueNetIdRepl PlayerId;

	UPROPERTY()
	FString PlayerName;


};