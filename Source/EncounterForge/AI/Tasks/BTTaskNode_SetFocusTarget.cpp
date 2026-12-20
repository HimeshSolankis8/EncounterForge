// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/AI/Tasks/BTTaskNode_SetFocusTarget.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"

UBTTaskNode_SetFocusTarget::UBTTaskNode_SetFocusTarget()
{
	NodeName = "Set Focus Target";


	FocusTarget.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTaskNode_SetFocusTarget, FocusTarget));
	FocusTarget.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTaskNode_SetFocusTarget, FocusTarget), AActor::StaticClass());

}

void UBTTaskNode_SetFocusTarget::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (const UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		FocusTarget.ResolveSelectedKey(*BBAsset);
	}
}

EBTNodeResult::Type UBTTaskNode_SetFocusTarget::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIC = OwnerComp.GetAIOwner();
	const UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();


	if (!AIC || !BB) return EBTNodeResult::Failed;


	if (FocusTarget.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())
	{
		AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(FocusTarget.SelectedKeyName));
		if (TargetActor)
		{
			AIC->SetFocus(TargetActor, EAIFocusPriority::Gameplay);

			return EBTNodeResult::Succeeded;
		}
	}
	else if (FocusTarget.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
	{
		FVector TargetLocation = BB->GetValueAsVector(FocusTarget.SelectedKeyName);
		if (FAISystem::IsValidLocation(TargetLocation))
		{
			AIC->SetFocalPoint(TargetLocation, EAIFocusPriority::Gameplay);
			return EBTNodeResult::Succeeded;
		}
	}
	else
	{
		return EBTNodeResult::Failed;
	}

	return EBTNodeResult::Failed;
}

FString UBTTaskNode_SetFocusTarget::GetStaticDescription() const
{
	return FString::Printf(TEXT("Focus On: %s"), *FocusTarget.SelectedKeyName.ToString());
}
