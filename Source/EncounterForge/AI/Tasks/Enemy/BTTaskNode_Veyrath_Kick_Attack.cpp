// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/AI/Tasks/Enemy/BTTaskNode_Veyrath_Kick_Attack.h"
#include "EncounterForge/Enemy/Archetypes/VeyrathRegular.h"
#include "AIController.h"

UBTTaskNode_Veyrath_Kick_Attack::UBTTaskNode_Veyrath_Kick_Attack()
{
	NodeName = "Kick Attack (Veyrath)";

	bCreateNodeInstance = true;   // each AI gets its own copy of this task
	bNotifyTaskFinished = true;   // makes OnTaskFinished get called
}

EBTNodeResult::Type UBTTaskNode_Veyrath_Kick_Attack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{

	if (!OwnerComp.GetAIOwner() || !OwnerComp.GetAIOwner()->GetPawn())
	{
		return EBTNodeResult::Failed;
	}

	AVeyrathRegular* Enemy = Cast<AVeyrathRegular>(OwnerComp.GetAIOwner()->GetPawn());

	if (Enemy)
	{
		CachedOwnerComp = &OwnerComp;
		CachedEnemy = Enemy;


		Enemy->OnAttackEnd.AddDynamic(this, &UBTTaskNode_Veyrath_Kick_Attack::OnAttackFinish);

		Enemy->KickAttack();


		return EBTNodeResult::InProgress;
	}
	else
	{
		return EBTNodeResult::Failed;
	}
}

void UBTTaskNode_Veyrath_Kick_Attack::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	// Runs on success, failure or abort, so cleanup lives here
	if (AVeyrathRegular* Enemy = CachedEnemy.Get())
	{
		Enemy->OnAttackEnd.RemoveDynamic(this, &UBTTaskNode_Veyrath_Kick_Attack::OnAttackFinish);
	}

	Super::OnTaskFinished(OwnerComp, NodeMemory,TaskResult);
}

void UBTTaskNode_Veyrath_Kick_Attack::OnAttackFinish()
{
	if (UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get())
	{
		FinishLatentTask(*OwnerComp, EBTNodeResult::Succeeded);
	}
}
