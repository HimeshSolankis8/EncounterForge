// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Combat/AOE/BaseAOE.h"

// Sets default values
ABaseAOE::ABaseAOE()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABaseAOE::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABaseAOE::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

