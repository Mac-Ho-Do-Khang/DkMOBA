#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DkCharacterDisplay.generated.h"

class UDkPrimaryDA_CharacterDefinition;
class UCameraComponent;
class USkeletalMeshComponent;

/**
 * 
 */
UCLASS()
class ADkCharacterDisplay : public AActor
{
	GENERATED_BODY()
	
public:	

	ADkCharacterDisplay();

	void ConfigureWithCharacterDefinition(const UDkPrimaryDA_CharacterDefinition* CharacterDefinition);

private:

	UPROPERTY(VisibleDefaultsOnly, Category = "Visual")
	USkeletalMeshComponent* MeshComponent;

	UPROPERTY(VisibleDefaultsOnly, Category = "Visual")
	UCameraComponent* CameraComponent;

};
