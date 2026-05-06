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
 * 
 */
class IDkRenderActorTargetInterface
{
	GENERATED_BODY()


public:

	virtual FVector GetCaptureLocalPosition() const = 0;

	virtual FRotator GetCaptureLocalRotation() const = 0;
};
