// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EncounterForge/AI/DataTypes/MovementSpeedTypes.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "BTTask_SetMovementSpeed.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API UBTTask_SetMovementSpeed : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTTask_SetMovementSpeed();

	// Set Movement Speed form Editor
	UPROPERTY(EditAnywhere, Category = "Blackboard")
	EMovementSpeed NewSpeed = EMovementSpeed::EMS_Normal;

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString GetStaticDescription() const override;
	
};
