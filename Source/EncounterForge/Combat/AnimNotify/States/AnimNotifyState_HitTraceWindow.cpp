// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Combat/AnimNotify/States/AnimNotifyState_HitTraceWindow.h"
#include "EncounterForge/Combat/BaseCombatComponent.h"
#include "Components/SkeletalMeshComponent.h"

void UAnimNotifyState_HitTraceWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	const AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	UBaseCombatComponent* Combat = Owner->GetComponentByClass<UBaseCombatComponent>();

	if (Owner && Combat)
	{
		Combat->OnHitTraceTick.Broadcast();
	}
}

void UAnimNotifyState_HitTraceWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	const AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	UBaseCombatComponent* Combat = Owner->GetComponentByClass<UBaseCombatComponent>();

	if (Owner && Combat)
	{
		Combat->OnHitTraceEnd();
	}
}
