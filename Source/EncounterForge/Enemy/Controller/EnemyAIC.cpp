// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/Controller/EnemyAIC.h"
#include "EncounterForge/Enemy/EncounterEnemyBase.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Sight.h"
#include "Perception/AISenseConfig_Damage.h"
#include "Perception/AISense_Damage.h"

AEnemyAIC::AEnemyAIC()
{
	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	SetPerceptionComponent(*AIPerception);

	// Sight
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1500.f;
	SightConfig->LoseSightRadius = 2000.f;
	SightConfig->PeripheralVisionAngleDegrees = 60.f;   // half angle = 120 total
	SightConfig->SetMaxAge(5.f);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	// Damage
	DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("DamageConfig"));
	DamageConfig->SetMaxAge(5.f);


	AIPerception->ConfigureSense(*SightConfig);
	AIPerception->ConfigureSense(*DamageConfig);
	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());


}

void AEnemyAIC::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	AIPerception->OnTargetPerceptionUpdated.AddUniqueDynamic(this, &AEnemyAIC::OnTargetPerceptionUpdated);
	AIPerception->OnPerceptionUpdated.AddUniqueDynamic(this, &AEnemyAIC::OnPerceptionUpdated);
}

void AEnemyAIC::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	EnemyChr = Cast<AEncounterEnemyBase>(InPawn);
}

void AEnemyAIC::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
}

void AEnemyAIC::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
}
