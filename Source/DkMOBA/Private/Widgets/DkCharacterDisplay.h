#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DkCharacterDisplay.generated.h"

class UDkPrimaryDA_CharacterDefinition;
class UCameraComponent;
class USkeletalMeshComponent;

/**
 * @brief World actor used by UI scenes to render a preview mesh for a character definition.
 */
UCLASS()
class ADkCharacterDisplay : public AActor
{
	GENERATED_BODY()
	
public:	

	ADkCharacterDisplay();

	/** @brief Configures the character display with the given character definition. */
	void ConfigureWithCharacterDefinition(const UDkPrimaryDA_CharacterDefinition* CharacterDefinition);

private:

	/** @brief The mesh component used to display the character. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Visual")
	USkeletalMeshComponent* MeshComponent;

	/** @brief The camera component used to view the character. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Visual")
	UCameraComponent* CameraComponent;

};
