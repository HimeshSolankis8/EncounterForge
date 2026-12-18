// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/Controller/EnemyAIC.h"
#include "EncounterForge/Enemy/EncounterEnemyBase.h"

#include "TimerManager.h"
#include "Engine/World.h"

#include "Perception/AIPerceptionComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"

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

// =============================================================================================================
// -----------------Initialization & Possession-----------------
// =============================================================================================================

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

	if (EnemyChr) SmartEnemy = Cast<ISmartEnemy>(EnemyChr);

	if (!SmartEnemy->GetBehaviorTree())
	{ 
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red,
				FString::Printf(TEXT("No Behavior Tree assigned to enemy: %s"), *GetNameSafe(InPawn)));
		}

		return;
	}

	if (RunBehaviorTree(SmartEnemy->GetBehaviorTree()))
	{
		OnBehaviorTreeStarted();

		GetWorld()->GetTimerManager().SetTimer(ForgettenActorCheckingTimer, this, &AEnemyAIC::CheckIfAnyActorHaveForgetted, 1.f, true);
	}

}

void AEnemyAIC::OnBehaviorTreeStarted()
{
	// Start with Passive State
	SetPassiveState();

	if (EnemyChr && SmartEnemy.IsValid())
	{
		// SET Ideal Range for Possessed Enemy
		GetBlackboardComponent()->SetValueAsFloat(AttackRadiusKey, SmartEnemy->GetEnemyIdealRange().AttackRadius);
		GetBlackboardComponent()->SetValueAsFloat(DefendRadiusKey, SmartEnemy->GetEnemyIdealRange().DefendRadius);
	}
	
}

// =============================================================================================================
// -----------------AI Perceptions-----------------
// =============================================================================================================

void AEnemyAIC::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor || Actor->GetClass() == EnemyChr->GetClass()) return;

	if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
	{
		if (Stimulus.WasSuccessfullySensed()) 
		{
			HandleSensedSight(Actor);
		}
		else
		{
			HandleLostSight(Actor, Actor->GetActorLocation());
		}
	}
	else if (Stimulus.Type == UAISense::GetSenseID<UAISense_Damage>())
	{
		HandleSensedDamage(Actor);
	}
}

void AEnemyAIC::OnPerceptionUpdated(const TArray<AActor*>& UpdatedActors)
{
}

void AEnemyAIC::CheckIfAnyActorHaveForgetted()
{

	TArray<AActor*> OutActors;
	AIPerception->GetKnownPerceivedActors(UAISense_Sight::StaticClass(), OutActors);

	if (KnownSeenTargetActors.Num() != OutActors.Num())
	{
		for (auto KnownActor : KnownSeenTargetActors)
		{
			if (!OutActors.Contains(KnownActor))
			{
				HandleForgetActor(KnownActor);
				return;
			}
		}
	}
}

// =============================================================================================================
// -----------------States Handles-----------------
// =============================================================================================================

void AEnemyAIC::SetPassiveState()
{

	AttackTarget = nullptr;

	GetBlackboardComponent()->SetValueAsEnum(EnemyStateKey, (uint8)EEnemyAiState::EEAS_Passive);
}

void AEnemyAIC::SetAttackState(AActor* Target)
{
	if (AttackTarget) return;

	GetBlackboardComponent()->SetValueAsEnum(EnemyStateKey, (uint8)EEnemyAiState::EEAS_Attacking);
	GetBlackboardComponent()->SetValueAsObject(AttackTargetKey, Target);

	AttackTarget = Target;

}

void AEnemyAIC::SetSeekingState(FVector Location)
{

	GetBlackboardComponent()->SetValueAsVector(PointOfInterestKey, Location);

	GetBlackboardComponent()->SetValueAsEnum(EnemyStateKey, (uint8)EEnemyAiState::EEAS_Seeking);
}

// =============================================================================================================
// -----------------Sensed Handles-----------------
// =============================================================================================================

void AEnemyAIC::HandleSensedSight(AActor* OtherActor)
{
	if (!OtherActor) return;

	KnownSeenTargetActors.AddUnique(OtherActor);

	switch (GetCurrentState())
	{
		case EEnemyAiState::EEAS_Passive:
		{
			SetAttackState(OtherActor);
			break;
		}
		default:
			break;
	}

}

void AEnemyAIC::HandleLostSight(AActor* OtherActor, FVector LastLocation)
{
	if (OtherActor != AttackTarget) return;

	switch (GetCurrentState())
	{
		case EEnemyAiState::EEAS_Attacking:
		{
			SetSeekingState(LastLocation);
			break;
		}
		default:
			break;
	}

}

void AEnemyAIC::HandleSensedDamage(AActor* OtherActor)
{
	if (!OtherActor) return;

	switch (GetCurrentState())
	{
		case EEnemyAiState::EEAS_Passive:
		{
			SetAttackState(OtherActor);
			break;
		}
		case EEnemyAiState::EEAS_Seeking:
		{
			SetAttackState(OtherActor);
			break;
		}
		default:
			break;
	}
}

void AEnemyAIC::HandleForgetActor(AActor* ForgetActor)
{
	if (ForgetActor == AttackTarget)
	{
		KnownSeenTargetActors.Remove(ForgetActor);

		SetPassiveState();

		GetBlackboardComponent()->SetValueAsObject(AttackTargetKey, nullptr);
	}
}

// =============================================================================================================
// -----------------Getters & Setters-----------------
// =============================================================================================================

EEnemyAiState AEnemyAIC::GetCurrentState()
{
	return static_cast<EEnemyAiState>(GetBlackboardComponent()->GetValueAsEnum(EnemyStateKey));
}