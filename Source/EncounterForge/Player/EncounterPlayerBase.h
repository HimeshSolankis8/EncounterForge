// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Character/EncounterCharacterBase.h"
#include "PlayerDataTypes.h"
#include "EncounterPlayerBase.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API AEncounterPlayerBase : public AEncounterCharacterBase
{
	GENERATED_BODY()

public:

	UPROPERTY(BlueprintReadOnly, Category = "Status")
	EPlayerActionStates CurActionState = EPlayerActionStates::EPAS_Unoccupied;
	
};
