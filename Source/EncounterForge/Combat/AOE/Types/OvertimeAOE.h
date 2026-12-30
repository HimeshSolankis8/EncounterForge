// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/AOE/AOE.h"
#include "OvertimeAOE.generated.h"

UCLASS()
class ENCOUNTERFORGE_API AOvertimeAOE : public AAOE
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AOvertimeAOE();
	
	
	FTimerHandle OvertimeAOE;
	FTimerHandle DestroyAOE;
	
	void DestroyAOEOvertime();
	
	virtual bool Trigger() override;
	
	void ExecuteAOE();
	
	void SpawnEffects();
	void PlaySound();
	
};
