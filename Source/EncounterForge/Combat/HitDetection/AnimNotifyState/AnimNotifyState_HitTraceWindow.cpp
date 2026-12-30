// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifyState_HitTraceWindow.h"
#include "Components/SkeletalMeshComponent.h"
#include "EncounterForge/Combat/HitDetection/HitDetectionComponent.h"

void UAnimNotifyState_HitTraceWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	const AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	UHitDetectionComponent* HitDetectionComponent = Owner->GetComponentByClass<UHitDetectionComponent>();

	if (Owner && HitDetectionComponent)
	{
		HitDetectionComponent->StartHitDetectionTick.Broadcast();
	}
}

void UAnimNotifyState_HitTraceWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	const AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	UHitDetectionComponent* HitDetectionComponent = Owner->GetComponentByClass<UHitDetectionComponent>();

	if (Owner && HitDetectionComponent)
	{
		HitDetectionComponent->OnHitDetectionEnd();
	}
}
