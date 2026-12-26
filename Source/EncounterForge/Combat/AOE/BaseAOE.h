// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AOE_Defination.h"
#include "BaseAOE.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAOESphereOverlapActors, TArray<AActor*>, OutActors);

UCLASS()
class ENCOUNTERFORGE_API ABaseAOE : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseAOE();


public:

	UFUNCTION(BlueprintCallable)
	virtual bool Trigger();
	
	void ActivateAOE();
	virtual void ExecuteAOE();
	
	virtual void SpawnEffects();
	virtual void PlaySound();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly,  Category = "AOE")
	bool DebugAOESphere = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AOE")
	TObjectPtr<UAOE_Defination> AOE;


	UPROPERTY(BlueprintAssignable, Category = "AOE")
	FOnAOESphereOverlapActors OnAOESphereOverlapActors;

};
