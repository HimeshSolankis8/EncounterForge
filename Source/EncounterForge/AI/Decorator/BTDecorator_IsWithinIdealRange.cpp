// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/AI/Decorator/BTDecorator_IsWithinIdealRange.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Float.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

UBTDecorator_IsWithinIdealRange::UBTDecorator_IsWithinIdealRange()
{

	NodeName = "Is Within Ideal Range";

	bNotifyTick = true;
	bNotifyBecomeRelevant = true;

	AttackTargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_IsWithinIdealRange, AttackTargetKey), AActor::StaticClass());
	IdealRangeKey.AddFloatFilter(this, GET_MEMBER_NAME_CHECKED(UBTDecorator_IsWithinIdealRange, IdealRangeKey));

}

void UBTDecorator_IsWithinIdealRange::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		AttackTargetKey.ResolveSelectedKey(*BBAsset);
		IdealRangeKey.ResolveSelectedKey(*BBAsset);
	}
}

bool UBTDecorator_IsWithinIdealRange::CalculateRawConditionValue(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) const
{

	const AAIController* AIC = OwnerComp.GetAIOwner();
	const UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();

	if (!AIC || !BB) return false;

	const APawn* Enemy = AIC->GetPawn();
	AActor* AttackTarget = Cast<AActor>(BB->GetValueAsObject(AttackTargetKey.SelectedKeyName));

	if (!Enemy || !AttackTarget) return false;

	const float IdealRange = BB->GetValueAsFloat(IdealRangeKey.SelectedKeyName);


	const float Distance = Enemy->GetDistanceTo(AttackTarget);

	return (Distance - 20.f) <= IdealRange;
}

void UBTDecorator_IsWithinIdealRange::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FIsWithinIdealRangeMemory* Mem = CastInstanceNodeMemory<FIsWithinIdealRangeMemory>(NodeMemory);
	Mem->bLastResult = CalculateRawConditionValue(OwnerComp, NodeMemory);
}

void UBTDecorator_IsWithinIdealRange::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	FIsWithinIdealRangeMemory* Mem = CastInstanceNodeMemory<FIsWithinIdealRangeMemory>(NodeMemory);
	const bool bNow = CalculateRawConditionValue(OwnerComp, NodeMemory);

	if (bNow != Mem->bLastResult)
	{
		Mem->bLastResult = bNow;

		ConditionalFlowAbort(OwnerComp, EBTDecoratorAbortRequest::ConditionResultChanged);
	}
}
