// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Combat/AOE/BaseAOE.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"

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

void ABaseAOE::SpawnAOESphere()
{
	if (DebugAOESphere) 
	{
		DrawDebugSphere(GetWorld(), GetActorLocation(), AOERadius, 12, FColor::Cyan);
	}

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_PhysicsBody));

	TArray<AActor*> ActorsToIgnore;
	if (IgnoreInstigator) { ActorsToIgnore.Add(GetInstigator()); }


	TArray<AActor*> OutActors;

	const bool bHit = UKismetSystemLibrary::SphereOverlapActors(
		this,                                
		GetActorLocation(),      
		AOERadius,                               
		ObjectTypes,
		nullptr,
		ActorsToIgnore, 
		OutActors);

	if (bHit) { OnAOESphereOverlapActors.Broadcast(OutActors); }

}

