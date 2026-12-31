// Fill out your copyright notice in the Description page of Project Settings.


#include "HitDetectionComponent.h"

#include "EncounterForge/Combat/Combat.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


bool UHitDetectionComponent::InitHitDetection()
{
	StartHitDetectionTick.AddDynamic(this, &ThisClass::UHitDetectionComponent::OnHitDetectionBegin);
	return true;
}

void UHitDetectionComponent::OnHitDetectionBegin()
{
	HitDetectedActors.Empty();
	
	// Start the Primary Hit Detection
	GetWorld()->GetTimerManager().SetTimer
		(Primary_HitDetection_TimerHandle, this, &ThisClass::PrimaryHitDetectionTick, HitDetectionTickRate, true);

	// Start the Second Weapon Hit Detection if Any
	if (bEnableSecond_HitDetection)
	{
		GetWorld()->GetTimerManager().SetTimer
			(Secondary_HitDetection_TimerHandle, this, &ThisClass::SecondaryHitDetectionTick, HitDetectionTickRate, true);
	}
}

void UHitDetectionComponent::OnHitDetectionEnd()
{
	HitDetectedActors.Empty();
	StartHitDetectionTick.RemoveAll(this);

	GetWorld()->GetTimerManager().ClearTimer(Primary_HitDetection_TimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(Secondary_HitDetection_TimerHandle);
}

void UHitDetectionComponent::PrimaryHitDetectionTick()
{
	// Check if the owner implements the IAttack interface
	if (AActor* OwnerActor = GetOwner())
	{
		if (OwnerActor->GetClass()->ImplementsInterface(UCombat::StaticClass()))
		{
			FTracingLocation2V TracingLocation = ICombat::Execute_GetPrimaryTracingLocation(OwnerActor);
			
			// Perform the hit trace using the obtained tracing location
			PerformHitDetection(TracingLocation.StartLocation, TracingLocation.EndLocation);
			return;
		}
	}
	OnHitDetectionEnd();
}

void UHitDetectionComponent::SecondaryHitDetectionTick()
{
	if (AActor* OwnerActor = GetOwner())
	{
		if (OwnerActor->GetClass()->ImplementsInterface(UCombat::StaticClass()))
		{
			FTracingLocation2V TracingLocation = ICombat::Execute_GetSecondaryTracingLocation(OwnerActor);
			
			// Perform the hit trace using the obtained tracing location
			PerformHitDetection(TracingLocation.StartLocation, TracingLocation.EndLocation);
			return;
		}
	}
	OnHitDetectionEnd();
}

void UHitDetectionComponent::PerformHitDetection(FVector Start, FVector End)
{
	// Define the object types to trace against (e.g., pawns and physics bodies)
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_PhysicsBody));

	// Define the actors to ignore during the trace
	TArray<AActor*> IgnoredActors;
	IgnoredActors.Add(GetOwner());

	// Passing HitResults by reference to store the results
	TArray<FHitResult> HitResults;

	// Perform the Sphere Trace Multi by Channel
	UKismetSystemLibrary::SphereTraceMultiForObjects(
		GetWorld(),
		Start,
		End,
		HitTraceRadius,
		ObjectTypes,
		false, // bTraceComplex
		IgnoredActors,
		EDrawDebugTrace::None, // Change to ForDuration or Persistent for debugging
		HitResults,
		true // bIgnoreSelf
	);
	
	for (auto Hit : HitResults)
	{
		AActor* Actor = Hit.GetActor();
		if (!Actor || HitDetectedActors.Contains(Actor)) continue;
		
		HitDetectedActors.Add(Actor);
		HitDetectActor.Broadcast(Hit);
	}
}

void UHitDetectionComponent::PlayHitEffects(const FVector& ImpactPoint) const
{
	if (HitImpactParticle)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitImpactParticle, ImpactPoint);
	}
	else if (HitImpactNiagara)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), HitImpactNiagara, ImpactPoint);
	}
	if (HitImpactNiagara)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), HitImpactSound, ImpactPoint);
	}
}


