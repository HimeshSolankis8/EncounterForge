// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/AI/Tasks/BTTask_SetMovementSpeed.h"
#include "EncounterForge/Enemy/SmartEnemy.h"
#include "AIController.h"
#include "GameFramework/Pawn.h"


UBTTask_SetMovementSpeed::UBTTask_SetMovementSpeed()
{
	NodeName = "Set Movement Speed";
}

EBTNodeResult::Type UBTTask_SetMovementSpeed::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	AAIController* AIC = OwnerComp.GetAIOwner();
	APawn* Chr = AIC ? AIC->GetPawn() : nullptr;

	if (!Chr) return EBTNodeResult::Failed;

	if (ISmartEnemy* ISE = Cast<ISmartEnemy>(Chr))
	{
		ISE->SetMovementSpeed(NewSpeed);

		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}

FString UBTTask_SetMovementSpeed::GetStaticDescription() const
{
	const UEnum* EnumPtr = StaticEnum<EMovementSpeed>();

	return FString::Printf(TEXT("Speed: %s"), *EnumPtr->GetDisplayNameTextByValue(static_cast<int64>(NewSpeed)).ToString());
}
