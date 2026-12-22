// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskNode_Veyrath_Kick_Attack.generated.h"

/**
 * 
 */
UCLASS(Category = "Enemy | Veyrath")
class ENCOUNTERFORGE_API UBTTaskNode_Veyrath_Kick_Attack : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTaskNode_Veyrath_Kick_Attack();



protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

	UFUNCTION()
	void OnAttackFinish();

	TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
	TWeakObjectPtr<class AVeyrathRegular> CachedEnemy;
};
