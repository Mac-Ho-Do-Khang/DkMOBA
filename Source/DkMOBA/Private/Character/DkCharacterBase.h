// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DkCharacterBase.generated.h"

UCLASS()
class ADkCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	/** @brief Sets default values for this character's properties */
	ADkCharacterBase();

protected:
	/** @brief Called when the game starts or when spawned */
	virtual void BeginPlay() override;

public:
	/** @brief Called every frame */
	virtual void Tick(float DeltaTime) override;

};
