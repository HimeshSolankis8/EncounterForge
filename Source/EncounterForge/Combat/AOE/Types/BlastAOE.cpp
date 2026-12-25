// Fill out your copyright notice in the Description page of Project Settings.


#include "BlastAOE.h"


// Sets default values
ABlastAOE::ABlastAOE()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ABlastAOE::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABlastAOE::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

