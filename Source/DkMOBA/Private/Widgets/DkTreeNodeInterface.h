#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DkTreeNodeInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDkTreeNodeInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class IDkTreeNodeInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	virtual UUserWidget* GetWidget() const = 0;

	virtual TArray<const IDkTreeNodeInterface*> GetInputs() const = 0;

	virtual TArray<const IDkTreeNodeInterface*> GetOutputs() const = 0;

	virtual const UObject* GetItemObject() const = 0;

};
