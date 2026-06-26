#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "DkTargetActor_GroundPick.generated.h"

class UDecalComponent;

/**
 * @brief Gameplay Ability Target Actor that performs a line trace from the camera to pick a point on the ground.
 *
 * Displays a decal at the traced location as visual feedback and gathers all actors
 * within a configurable radius upon confirmation.
 */
UCLASS()
class ADkTargetActor_GroundPick : public AGameplayAbilityTargetActor
{
	GENERATED_BODY()

public:

	ADkTargetActor_GroundPick();

	/** @brief Defines the logic for confirming targeting and continuing with the ability execution. */
	virtual void ConfirmTargetingAndContinue() override;

	/** @brief Sets the radius of the targeting area. */
	void SetTraceRadius(float NewRadius);

	/** @brief Sets the distance for the trace from the camera view. */
	void SetTraceDistance(float NewDistance);

	/** @brief Configures the targeting options to specify whether hostile and friendly actors should be considered valid targets. */
	void SetTargetOptions(bool bTargetFriendly, bool bTargetHostile = true);

	/** @brief Configures whether to draw debug visuals for the targeting area and trace. */
	void SetShouldDrawDebug(bool bShouldDraw);

private:

	/** @brief Called every frame. */
	virtual void Tick(float DeltaSeconds) override;
	
	/** @brief Performs a line trace to determine the target point on the ground based on the player's aim. */
	FVector GetTargetPoint() const;

	/** @brief Decal component used to visually indicate the selected ground target position. */
	UPROPERTY(VisibleDefaultsOnly, Category = "Visual")
	UDecalComponent* DecalComponent;

	/** @brief The distance for the trace from the camera view. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float TraceDistance{ 2000.f };

	/** @brief The radius of the area around the target point that will be considered for targeting. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	float TraceRadius{ 300.f };

	/** @brief Whether to draw debug visuals for the targeting area and trace. */
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	bool bDrawDebug{};

	/** @brief Whether the targeting should consider hostile actors as valid targets. */
	bool bShouldTargetHostileActors{ true };

	/** @brief Whether the targeting should consider friendly actors as valid targets. */
	bool bShouldTargetFriendlyActors{ false };

};
