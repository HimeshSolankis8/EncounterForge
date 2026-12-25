// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/AOE/BaseAOE.h"
#include "OvertimeAOE.generated.h"

UCLASS()
class ENCOUNTERFORGE_API AOvertimeAOE : public ABaseAOE
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AOvertimeAOE();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
