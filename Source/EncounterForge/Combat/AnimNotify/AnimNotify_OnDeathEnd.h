// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_OnDeathEnd.generated.h"

/**
 * 
 */
UCLASS(meta = (DisplayName = "Death End"))
class ENCOUNTERFORGE_API UAnimNotify_OnDeathEnd : public UAnimNotify
{
	GENERATED_BODY()

public:
    
    virtual void Notify(USkeletalMeshComponent* MeshComp,
        UAnimSequenceBase* Animation,
        const FAnimNotifyEventReference& EventReference) override;

   
    virtual FString GetNotifyName_Implementation() const override;
};
