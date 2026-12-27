// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/EncounterEnemyBase.h"

#include "EncounterForge/Combat/CombatComponent.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EncounterForge/Enemy/Controller/EnemyAIC.h"


AEncounterEnemyBase::AEncounterEnemyBase()
{
	MyTeam = ETeamType::ETT_C;

	// Set The Controller
	AIControllerClass = AEnemyAIC::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// Setup Defination
	if (EnemyDefination)
	{
		GetCharacterMovement()->bUseControllerDesiredRotation = EnemyDefination->bUseControllerDesiredRotation;
		GetCharacterMovement()->bOrientRotationToMovement = EnemyDefination->bOrientRotationToMovement;
	}
}

void AEncounterEnemyBase::HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint)
{
	Super::HandleOnHitReceived(bShouldKnockback, ImpactPoint);

	if (!EnemyDefination->HitReactMontage || !CombatComponent) return;

	float Angle = CombatComponent->GetHitDirection(ImpactPoint);
	FName SectionName = CombatComponent->GetHitDirectionNameByAngle(Angle);

	if (GetMesh()->GetAnimInstance())
	{
		PlayAnimMontage(EnemyDefination->HitReactMontage);
		GetMesh()->GetAnimInstance()->Montage_JumpToSection(SectionName, EnemyDefination->HitReactMontage);
	}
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

void AEncounterEnemyBase::SetMovementSpeed(EMovementSpeed MovementSpeed)
{
	if (!EnemyDefination || !GetCharacterMovement()) return;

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

	return;
}

FEnemyIdealRange AEncounterEnemyBase::GetEnemyIdealRange()
{
	return FEnemyIdealRange(EnemyDefination->DefendRange, EnemyDefination->AttackRange);
}
