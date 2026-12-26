// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Combat/AnimNotify/States/AnimNotifyState_HitTraceWindow.h"
#include "EncounterForge/Combat/CombatComponent.h"
#include "Components/SkeletalMeshComponent.h"

void UAnimNotifyState_HitTraceWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	const AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	UCombatComponent* Combat = Owner->GetComponentByClass<UCombatComponent>();

	if (Owner && Combat)
	{
		Combat->StartHitTraceTick.Broadcast();
	}
}

void UAnimNotifyState_HitTraceWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	const AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	UCombatComponent* Combat = Owner->GetComponentByClass<UCombatComponent>();

	if (Owner && Combat)
	{
		Combat->OnHitTraceEnd();
	}
}
