// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/AI/Tasks/BTTask_MoveToIdealRange.h"
#include "AIController.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "BrainComponent.h"
#include "GameFramework/Actor.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_float.h"


UBTTask_MoveToIdealRange::UBTTask_MoveToIdealRange()
{
	NodeName = "Move To Ideal Range";

	// Dropdown show only actor and float keys
	AttackTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_MoveToIdealRange, AttackTargetKey), AActor::StaticClass());
	IdealRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_MoveToIdealRange, IdealRangeKey));

}

void UBTTask_MoveToIdealRange::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (const UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		AttackTargetKey.ResolveSelectedKey(*BBAsset);
		IdealRangeKey.ResolveSelectedKey(*BBAsset);
	}
}

EBTNodeResult::Type UBTTask_MoveToIdealRange::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIC = OwnerComp.GetAIOwner();
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();

	if (!AIC || !BB || !AIC->GetPawn()) return EBTNodeResult::Failed;


	FAIMoveRequest MoveReq;
	MoveReq.SetUsePathfinding(true);
	MoveReq.SetAllowPartialPath(true);
	MoveReq.SetCanStrafe(false);


	bool bCanMove
	{
		AttackTargetKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass() &&
		IdealRangeKey.SelectedKeyType == UBlackboardKeyType_Float::StaticClass()
	};
		

	if (bCanMove)
	{
		AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(AttackTargetKey.SelectedKeyName));
		const float IdeadRange = BB->GetValueAsFloat(IdealRangeKey.SelectedKeyName);

		if (!TargetActor) return EBTNodeResult::Failed;

		MoveReq.SetGoalActor(TargetActor);
		MoveReq.SetAcceptanceRadius(IdeadRange);

	}
	else
	{
		return EBTNodeResult::Failed;
	}


	const FPathFollowingRequestResult Result = AIC->MoveTo(MoveReq);



	switch (Result.Code)
	{
	case EPathFollowingRequestResult::AlreadyAtGoal:
	{
		return EBTNodeResult::Succeeded;
	}
	case EPathFollowingRequestResult::RequestSuccessful:
	{
		WaitForMessage(OwnerComp, UBrainComponent::AIMessage_MoveFinished, Result.MoveId.GetID());
		return EBTNodeResult::InProgress;
	}
	default:

		return EBTNodeResult::Failed;
	}

}

EBTNodeResult::Type UBTTask_MoveToIdealRange::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (AAIController* AIC = OwnerComp.GetAIOwner())
	{
		AIC->StopMovement();  
	}
	return EBTNodeResult::Aborted;
}

FString UBTTask_MoveToIdealRange::GetStaticDescription() const
{

	return FString::Printf(TEXT("AttackTarget: %s\nIdealRange: %s"),
		*AttackTargetKey.SelectedKeyName.ToString(), *IdealRangeKey.SelectedKeyName.ToString());
}


