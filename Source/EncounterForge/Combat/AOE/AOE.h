// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AOE.generated.h"

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAOESphereOverlapActors, TArray<AActor*>, OutActors);

UCLASS()
class ENCOUNTERFORGE_API AAOE : public AActor
{
	GENERATED_BODY()
	
public:	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "AOE")
	virtual void Trigger();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly,  Category = "AOE")
	bool DebugAOESphere = false;
	
	UPROPERTY(BlueprintAssignable, Category = "AOE")
	FOnAOESphereOverlapActors AOE_DetectActors;
	
protected:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties")
	float AOERadius = 200.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Properties")
	bool bShouldOwnerAffect = true;
	

private:
	
	void ActivateAOE() const;
	virtual void ExecuteAOE();
	void PlayBlastEffects() const;

	
	
public: // Effects
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<USoundBase> BlastSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<class UNiagaraSystem> BlastNiagara;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effects")
	TObjectPtr<UParticleSystem> BlastParticle;

};
