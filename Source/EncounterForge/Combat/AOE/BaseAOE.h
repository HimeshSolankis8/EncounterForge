// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseAOE.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAOESphereOverlapActors, TArray<AActor*>, OutActors);


UCLASS()
class ENCOUNTERFORGE_API ABaseAOE : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseAOE();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;


public:

	UFUNCTION(BlueprintCallable)
	void SpawnAOESphere();


	UPROPERTY(EditAnywhere, Category = "AOE")
	bool DebugAOESphere = false;

	UPROPERTY(EditAnywhere, Category = "AOE")
	bool IgnoreInstigator = true;

	UPROPERTY(EditAnywhere, Category = "AOE")
	float AOERadius = 200.f;


	UPROPERTY(BlueprintAssignable, Category = "AOE")
	FOnAOESphereOverlapActors OnAOESphereOverlapActors;

};
