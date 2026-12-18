// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DetourCrowdAIController.h"
#include "EncounterForge/Enemy/DataType/EnemyDataTypes.h"
#include "EncounterForge/Enemy/SmartEnemy.h"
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


	UFUNCTION()
	void OnBehaviorTreeStarted();

	TWeakInterfacePtr<ISmartEnemy> SmartEnemy;


protected: // Blackbroad Keys

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blackbroad Keys")
	FName AttackTargetKey = FName("AttackTarget");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blackbroad Keys")
	FName EnemyStateKey = FName("EnemyState");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blackbroad Keys")
	FName PointOfInterestKey = FName("PointOfInterest");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blackbroad Keys")
	FName AttackRadiusKey = FName("AttackRadius");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blackbroad Keys")
	FName DefendRadiusKey = FName("DefendRadius");


public: // States Handles

	UFUNCTION(BlueprintCallable, Category = "State Handles")
	EEnemyAiState GetCurrentState();

	UFUNCTION(BlueprintCallable, Category = "State Handles")
	void SetPassiveState();
	
	UFUNCTION(BlueprintCallable, Category = "State Handles")
	void SetAttackState(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "State Handles")
	void SetSeekingState(FVector Location);


protected: // Stimulus Handles

	UPROPERTY()
	TArray<AActor*> KnownSeenTargetActors;

	UPROPERTY()
	AActor* AttackTarget;




	UFUNCTION(BlueprintCallable, Category = "Stimulus Handles")
	void HandleSensedSight(AActor* OtherActor);

	UFUNCTION(BlueprintCallable, Category = "Stimulus Handles")
	void HandleLostSight(AActor* OtherActor, FVector LastLocation);

	UFUNCTION(BlueprintCallable, Category = "Stimulus Handles")
	void HandleSensedDamage(AActor* OtherActor);


protected: // Forget AttackTarget

	FTimerHandle ForgettenActorCheckingTimer;

	UFUNCTION()
	void CheckIfAnyActorHaveForgetted();

	UFUNCTION()
	void HandleForgetActor(AActor* ForgetActor);
	


};
