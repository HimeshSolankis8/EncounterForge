// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Combat/AOE/AOE.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

void AAOE::Trigger()
{
	ExecuteAOE();
}

void AAOE::ActivateAOE() const
{
	if (DebugAOESphere) 
	{
		DrawDebugSphere(GetWorld(), GetActorLocation(), AOERadius, 12, FColor::Cyan);
	}

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_PhysicsBody));

	TArray<AActor*> ActorsToIgnore;
	if (!bShouldOwnerAffect) { ActorsToIgnore.Add(GetInstigator()); }
	
	TArray<AActor*> OutActors;

	const bool bHit = UKismetSystemLibrary::SphereOverlapActors(
		this,                                
		GetActorLocation(),      
		AOERadius,                               
		ObjectTypes,
		nullptr,
		ActorsToIgnore, 
		OutActors);

	if (bHit) { AOE_DetectActors.Broadcast(OutActors); }
}

void AAOE::ExecuteAOE()
{
	ActivateAOE();
	PlayBlastEffects();
}

void AAOE::PlayBlastEffects() const
{
	if (BlastSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, BlastSound, GetActorLocation());
	}
	if (BlastNiagara)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation
			(this, BlastNiagara, GetActorLocation(), GetActorRotation());
		return;
	}
	else if (BlastParticle)
	{
		UGameplayStatics::SpawnEmitterAtLocation
			(this, BlastParticle, GetActorLocation(), GetActorRotation());
		return;
	}
}

