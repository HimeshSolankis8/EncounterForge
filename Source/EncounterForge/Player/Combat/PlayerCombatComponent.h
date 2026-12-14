// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/BaseCombatComponent.h"
#include "DodgeData.h"
#include "PlayerCombatComponent.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API UPlayerCombatComponent : public UBaseCombatComponent
{
	GENERATED_BODY()

public:

	float GetDodgeDirection();

	FName GetDogdeName(float Angle);

	UPROPERTY(EditAnywhere, Category = "Data")
	TObjectPtr<UDataTable> DodgeTable;
	
};
