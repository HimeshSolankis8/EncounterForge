// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterEnemyBase.h"

AEncounterEnemyBase::AEncounterEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AEncounterEnemyBase::BeginPlay()
{
	Super::BeginPlay();

}

void AEncounterEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
