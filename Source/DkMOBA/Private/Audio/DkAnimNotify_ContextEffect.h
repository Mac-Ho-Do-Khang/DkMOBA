#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"

#include "DkAnimNotify_ContextEffect.generated.h"

/**
 * @brief Animation notify that triggers a surface-aware motion effect (e.g. a footstep) on the animated character.
 *
 * Place it on the relevant animation frame and set the effect tag/socket. On fire, it forwards to the owning
 * character's context-effect component, which resolves the surface and plays the matching sound and particles.
 */
UCLASS(meta = (DisplayName = "Play Context Effect"))
class UDkAnimNotify_ContextEffect : public UAnimNotify
{
	GENERATED_BODY()

public:

	/** @brief Forwards the effect request to the owning character's context-effect component. */
	virtual void Notify(
		USkeletalMeshComponent*         MeshComp,
		UAnimSequenceBase*              Animation,
		const FAnimNotifyEventReference& EventReference) override;

	/** @brief Uses the effect tag as the notify's display name in the animation timeline. */
	virtual FString GetNotifyName_Implementation() const override;

private:

	/** @brief The effect to play (e.g. a footstep effect). */
	UPROPERTY(EditAnywhere, Category = "Context Effect")
	FGameplayTag EffectTag;

	/** @brief The mesh socket the sound and particles are attached to, and traced from for the surface. */
	UPROPERTY(EditAnywhere, Category = "Context Effect")
	FName Socket;

	/** @brief Volume scale applied to the played sound. */
	UPROPERTY(EditAnywhere, Category = "Context Effect")
	float VolumeMultiplier{ 1.f };

	/** @brief Pitch scale applied to the played sound. */
	UPROPERTY(EditAnywhere, Category = "Context Effect")
	float PitchMultiplier{ 1.f };
};
