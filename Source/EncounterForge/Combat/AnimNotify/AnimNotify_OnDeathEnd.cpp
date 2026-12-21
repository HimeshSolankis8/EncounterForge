// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Combat/AnimNotify/AnimNotify_OnDeathEnd.h"
#include "Components/SkeletalMeshComponent.h"
#include "EncounterForge/Combat/Combat.h"

void UAnimNotify_OnDeathEnd::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);


	AActor* Owner = MeshComp->GetOwner();

	if (!Owner || !Owner->GetClass()->ImplementsInterface(UCombat::StaticClass())) return;


	ICombat::Execute_OnDeathEnd(Owner);
}

FString UAnimNotify_OnDeathEnd::GetNotifyName_Implementation() const
{
	return TEXT("DeathEnd");
}
