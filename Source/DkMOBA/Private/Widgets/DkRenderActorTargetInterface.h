#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DkRenderActorTargetInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDkRenderActorTargetInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * @brief Interface for actors that can serve as rendering targets in the scene capture system.
 *
 * Implementing classes provide a local capture position and rotation used by
 * `ADkActorRenderer` to correctly frame the actor in the render target.
 */
class IDkRenderActorTargetInterface
{
	GENERATED_BODY()


public:

	virtual FVector GetCaptureLocalPosition() const = 0;

	virtual FRotator GetCaptureLocalRotation() const = 0;
};
