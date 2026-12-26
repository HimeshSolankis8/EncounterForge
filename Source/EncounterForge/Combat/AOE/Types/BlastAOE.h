// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/AOE/BaseAOE.h"
#include "BlastAOE.generated.h"

UCLASS()
class ENCOUNTERFORGE_API ABlastAOE : public ABaseAOE
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABlastAOE();
	FTimerHandle DelayBlast;
	
	virtual bool Trigger() override;
	
	virtual void ExecuteAOE() override;
	
	virtual void SpawnEffects() override;
	virtual void PlaySound() override;
	
	
};
