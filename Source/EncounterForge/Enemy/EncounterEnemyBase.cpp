// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/EncounterEnemyBase.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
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
