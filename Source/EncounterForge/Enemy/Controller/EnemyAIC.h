// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DetourCrowdAIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyAIC.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API AEnemyAIC : public ADetourCrowdAIController
{
	GENERATED_BODY()

public:

	AEnemyAIC();


protected:

	virtual void PostInitializeComponents() override;

	virtual void OnPossess(APawn* InPawn) override;


	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	UFUNCTION()
	void OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors);

public:

	UPROPERTY(BlueprintReadOnly, Category = "References")
	class AEncounterEnemyBase* EnemyChr;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	TObjectPtr<class UAIPerceptionComponent> AIPerception;

	UPROPERTY(VisibleAnywhere, Category = "AI | Configs")
	TObjectPtr<class UAISenseConfig_Sight> SightConfig;

	UPROPERTY(VisibleAnywhere, Category = "AI | Configs")
	TObjectPtr<class UAISenseConfig_Damage> DamageConfig;

	
};
