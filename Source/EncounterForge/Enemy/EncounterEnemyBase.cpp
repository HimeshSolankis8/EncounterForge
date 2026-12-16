// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/EncounterEnemyBase.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EncounterForge/Enemy/Controller/EnemyAIC.h"


AEncounterEnemyBase::AEncounterEnemyBase()
{

	// Set The Controller
	AIControllerClass = AEnemyAIC::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;



}

bool AEncounterEnemyBase::GetIsEnemyDead()
{
	return DamageableComponent->IsDead();
}


// =============================================================================================================
// -----------------Interface SmartEnemy-----------------
// =============================================================================================================


UBehaviorTree* AEncounterEnemyBase::GetBehaviorTree()
{
	if (EnemyDefination) { return EnemyDefination->BehaviorTree; }
	return nullptr;
}

float AEncounterEnemyBase::SetMovementSpeed(EMovementSpeed MovementSpeed)
{
	if (!EnemyDefination || !GetCharacterMovement()) return 0.0f;

	float NewWalkSpeed{0.0f};

	switch (MovementSpeed)
	{
		case EMovementSpeed::EMS_Idle:

			NewWalkSpeed = 0.f;
			break;

		case EMovementSpeed::EMS_Normal:

			NewWalkSpeed = EnemyDefination->NormalSpeed;
			break;

		case EMovementSpeed::EMS_Sprint:

			if (EnemyDefination->bCanSprint)
			{
				NewWalkSpeed = EnemyDefination->SprintSpeed;
				break;
			}
			NewWalkSpeed = EnemyDefination->NormalSpeed;
			break;

		default:
			break;
	}

	GetCharacterMovement()->MaxWalkSpeed = NewWalkSpeed;

	return GetCharacterMovement()->MaxWalkSpeed;
}

FEnemyIdealRange AEncounterEnemyBase::GetEnemyIdealRange()
{
	return FEnemyIdealRange(EnemyDefination->DefendRange, EnemyDefination->AttackRange);
}
