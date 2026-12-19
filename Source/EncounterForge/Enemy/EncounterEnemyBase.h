// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Character/EncounterCharacterBase.h"
#include "EncounterForge/AI/DataTypes/MovementSpeedTypes.h"
#include "DataType/EnemyDefination.h"
#include "SmartEnemy.h"
#include "EncounterEnemyBase.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API AEncounterEnemyBase : public AEncounterCharacterBase, public ISmartEnemy
{
	GENERATED_BODY()

public:
	AEncounterEnemyBase();

public:


	UPROPERTY(EditAnywhere, Category = "Enemy")
	TObjectPtr<UEnemyDefination> EnemyDefination;

	UFUNCTION(BlueprintCallable)
	bool GetIsEnemyDead();

	/**
	*   Interface Functions
	*/

	virtual class UBehaviorTree* GetBehaviorTree();

	virtual void SetMovementSpeed(EMovementSpeed MovementSpeed) override;

	virtual FEnemyIdealRange GetEnemyIdealRange() override;

	
};
