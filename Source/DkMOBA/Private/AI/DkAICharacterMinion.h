#pragma once

#include "CoreMinimal.h"
#include "Character/DkCharacterBase.h"
#include "DkAICharacterMinion.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FDkOnMinionDied, ADkAICharacterMinion*);

/**
 * @brief AI-controlled minion character that belongs to a specific team and moves toward a goal.
 *
 * Applies a team-specific skin upon possession and supports respawning. Goal movement
 * is handled at lower priority than tasks defined in the character's Behavior Tree.
 */
UCLASS()
class ADkAICharacterMinion : public ADkCharacterBase
{
	GENERATED_BODY()

public:

	/** @brief Configure default values for this character's properties */
	virtual void BeginPlay() override;

	/** @brief Applied for listening server in P2P model. */
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;

	/** @brief Broadcast when this minion dies. */
	FDkOnMinionDied OnMinionDied;

	/** @brief Resets the character's state to alive. */
	void Revive();

	/** 
	 * @brief Sets the character's goal (i.e., a location to move towards).
	 * 
	 * Lower priority than tasks defined in the character's behavior tree.
	 */
	void SetGoal(AActor* NewGoal);

private:

	/** @brief Applies the appropriate skin based on the character's team. */
	void ApplyMeshBasedOnTeamID();

	/** @brief Map of team IDs to their corresponding skeletal mesh skins. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	TMap<FGenericTeamId, USkeletalMesh*> TeamMeshMap;

	/** @brief The default skeletal mesh to use if no specific mesh is found for the character's team. */
	UPROPERTY(EditDefaultsOnly, Category = "Visual")
	USkeletalMesh* DefaultMesh;

	/** @brief The name of the blackboard key used to store the character's current goal. */
	UPROPERTY(EditDefaultsOnly, Category = "Behavior Tree")
	FName GoalKeyName{ "Goal" };

	/** @brief Called when the character's team ID changes to update the mesh accordingly. */
	virtual void OnRep_TeamID() override;

	/** @brief Broadcasts OnMinionDied when this minion dies. */
	virtual void OnDead() override;
};
