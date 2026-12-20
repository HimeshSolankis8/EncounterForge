// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskNode_SetFocusTarget.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API UBTTaskNode_SetFocusTarget : public UBTTaskNode
{
	GENERATED_BODY()

public:

	UBTTaskNode_SetFocusTarget();


	UPROPERTY(EditAnywhere, Category = "Keys")
	FBlackboardKeySelector FocusTarget;

protected:

	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	virtual FString GetStaticDescription() const override;
	
};
