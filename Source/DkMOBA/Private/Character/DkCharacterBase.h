#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "AbilitySystemInterface.h"

#include "DkCharacterBase.generated.h"

class UDkAbilitySystemComponent;
class UDkAttributeSet;

UCLASS()
class ADkCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	/** @brief Sets default values for this character's properties */
	ADkCharacterBase();

	/** @brief Initializes the character's ability system component and applies initial effects (server-side) */
	void Init_ServerSide();

	/** @brief Initializes the character's ability system component (client-side) */
	void Init_ClientSide();

protected:
	/** @brief Called when the game starts or when spawned */
	virtual void BeginPlay() override;

public:
	/** @brief Called every frame */
	virtual void Tick(float DeltaTime) override;

// ----------------------------------------------------------------------------
// Gameplay Ability System
// ----------------------------------------------------------------------------

public:

	/** 
	 * @brief Returns the ability system component associated with this character
	 * 
	 * Must be implemented by any class that implements `IAbilitySystemInterface` to 
	 * provide access to the ability system component
	 */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

private:

	/** @brief The ability system component that manages this character's abilities and effects */
	UPROPERTY(VisibleDefaultsOnly, Category = "Gameplay Ability")
	TObjectPtr<UDkAbilitySystemComponent> DkAbilitySystemComponent;

	/** @brief The attribute set that defines this character's attributes (e.g., health, mana, strength) */
	UPROPERTY(VisibleDefaultsOnly, Category = "Gameplay Ability")
	TObjectPtr<UDkAttributeSet> DkAttributeSet;

};
