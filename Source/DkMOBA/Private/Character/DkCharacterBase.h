#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"

#include "DkCharacterBase.generated.h"

class UDkAbilitySystemComponent;
class UDkAttributeSet;
class UWidgetComponent;

UCLASS()
class ADkCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	/** @brief Sets default values for this character's properties */
	ADkCharacterBase();

	/** @brief Called only server-side when the character is possessed by a controller (player or AI) */
	virtual void PossessedBy(AController* NewController) override;

	/** @brief Initializes the character's ability system component and applies initial effects (server-side) */
	void Init_ServerSide();

	/** @brief Initializes the character's ability system component (client-side) */
	void Init_ClientSide();

	/** @brief Checks if this character is locally controlled by the player */
	bool IsLocallyControlledByPlayer() const;

protected:
	/** @brief Called when the game starts or when spawned */
	virtual void BeginPlay() override;

public:
	/** @brief Called every frame */
	virtual void Tick(float DeltaTime) override;

// ----------------------------------------------------------------------------
//							Gameplay Ability System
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

// ----------------------------------------------------------------------------
//										UI
// ----------------------------------------------------------------------------

private:

	/** @brief Widget component for displaying overhead stats (e.g., health bar, mana bar) above the character */
	UPROPERTY(VisibleDefaultsOnly, Category = "UI")
	TObjectPtr<UWidgetComponent> OverheadStatsWidgetComponent;

	/** @brief Configures the overhead stats widget to display the character's current attributes */
	void ConfigureOverheadStatsWidget();

	/** @brief The interval (in seconds) at which the overhead stats widget's visibility will be updated */
	UPROPERTY(VisibleDefaultsOnly, Category = "UI")
	float OverheadStatsWidgetVisibilityUpdateInterval{ 1.f };

	/** 
	 * @brief The distance squared at which the overhead stats widget will be visible to the player
	 * 
	 * Use squared distance for performance reasons to avoid costly square root calculations
	 */
	UPROPERTY(VisibleDefaultsOnly, Category = "UI")
	float OverheadStatsWidgetVisibilityDistanceSquared{ 1000000.f };

	/** @brief Timer handle for periodically updating the visibility of the overhead stats widget */
	FTimerHandle OverheadStatsWidgetVisibilityUpdateTimerHandle;

	/** @brief Updates the visibility of the overhead stats widget based on distance to the player and other factors */
	void UpdateOverheadStatsWidgetVisibility();

};
