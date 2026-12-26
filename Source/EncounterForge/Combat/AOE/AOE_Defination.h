// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AOE_Defination.generated.h"

/**
 * 
 */

class UNiagaraSystem;
class UParticleSystem;
class USoundBase;


UCLASS()
class ENCOUNTERFORGE_API UAOE_Defination : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties")
	float AOERadius = 200.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties")
	bool bShouldOwnerAffect = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties")
	bool bIsOvertimeAOE = false;
	
	
	
	
	// Blast AOE Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties",
		meta = (EditCondition = "!bIsOvertimeAOE", EditConditionHides))
	bool bShouldDelayBeforeBlast = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties",
		meta = (EditCondition = "!bIsOvertimeAOE && bShouldDelayBeforeBlast", EditConditionHides))
	float DelayTime = 1.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual", 
		meta = (EditCondition = "!bIsOvertimeAOE", EditConditionHides))
	TObjectPtr<UNiagaraSystem> BlastNiagara;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual", 
		meta = (EditCondition = "!bIsOvertimeAOE", EditConditionHides))
	TObjectPtr<UParticleSystem> BlastParticle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound", 
		meta = (EditCondition = "!bIsOvertimeAOE", EditConditionHides))
	TObjectPtr<USoundBase> BlastSound;
	
	
	
	// Overtime AOE Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties", 
		meta = (EditCondition = "bIsOvertimeAOE", EditConditionHides))
	int32 NumPulses = 2;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Properties", 
		meta = (EditCondition = "bIsOvertimeAOE", EditConditionHides))
	float OvertimeDuration = 3.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual", 
	meta = (EditCondition = "bIsOvertimeAOE", EditConditionHides))
	TObjectPtr<UNiagaraSystem> OvertimeNiagara;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual", 
		meta = (EditCondition = "bIsOvertimeAOE", EditConditionHides))
	TObjectPtr<UParticleSystem> OvertimeParticle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sound", 
		meta = (EditCondition = "bIsOvertimeAOE", EditConditionHides))
	TObjectPtr<USoundBase> OvertimeSound;
	
	
};
