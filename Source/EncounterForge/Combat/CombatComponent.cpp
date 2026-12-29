// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"

#include "NiagaraFunctionLibrary.h"
#include "TimerManager.h"
#include "AOE/AOE_Defination.h"
#include "AOE/Types/OvertimeAOE.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "EncounterForge/Combat/Combat.h"
#include "EncounterForge/Combat/Damageable/Damageable.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetMathLibrary.h"


// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================

// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetOwner())
	{
		OwningCharacter = Cast<AEncounterCharacterBase>(GetOwner());
	}
	
}

// =============================================================================================================
// -----------------Stamina Features-----------------
// =============================================================================================================

float UCombatComponent::IncreaseStamina(float Amount)
{
	if (Amount <= 0.0f) return Stamina;

	// Calculate the new stamina value
	float NewStamina = Stamina + Amount;

	// Clamp the stamina value to ensure it doesn't exceed MaxStamina
	Stamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	NewStamina = 0.0f;

	// Broadcast the stamina change event
	OnStaminaChanged.Broadcast(GetStamina());

	return Stamina;
}

float UCombatComponent::DecreaseStamina(float Amount)
{
	if (Stamina <= 0.0f || Amount <= 0.0f) return Stamina;

	// Calculate the new stamina value
	float NewStamina = Stamina - Amount;

	// Clamp the stamina value to ensure it doesn't go below 0
	Stamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	NewStamina = 0.0f;

	// Broadcast the stamina change event
	OnStaminaChanged.Broadcast(GetStamina());

	return Stamina;
}

bool UCombatComponent::UseStamina(float Amount)
{
	if (!HasEnoughStamina(Amount)) return false;

	DecreaseStamina(Amount);

	StartStaminaRegenDelayTimer();

	return true;
}


/**
*  Stamina Regeneration Timer Setup
*/

void UCombatComponent::OnStaminaRegenTimerTick()
{
	// If stamina is already at or above max, stop the timer
	if (Stamina >= MaxStamina) StopStaminaRegenTimers();

	// Increase stamina based on the regeneration rate
	IncreaseStamina(StaminaRegenRate());

}

void UCombatComponent::StartStaminaRegenTimer()
{
	// Start the stamina regeneration timer
	GetWorld()->GetTimerManager().SetTimer(StaminaRegenTimerHandle, this, &UCombatComponent::OnStaminaRegenTimerTick, 1.0f / 30.0f, true);
}

void UCombatComponent::StopStaminaRegenTimers()
{
	// Stop the stamina regeneration timer
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);

	// Stop the stamina regeneration delay timer if it's running
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenDelayTimerHandle);
}

void UCombatComponent::StartStaminaRegenDelayTimer()
{
	// Stop the stamina regeneration timer if it's running
	StopStaminaRegenTimers();

	// Start the stamina regeneration delay timer
	GetWorld()->GetTimerManager().SetTimer(StaminaRegenDelayTimerHandle, this, &UCombatComponent::StartStaminaRegenTimer, StaminaRegenDelay, false);
}


// =============================================================================================================
// -----------------Hit Trace Features-----------------
// =============================================================================================================

void UCombatComponent::InitializeAttackObject(const FDamageInfo DamageInfo)
{
	CurrentDamageInfo = DamageInfo;
	StartHitTraceTick.AddDynamic(this, &UCombatComponent::OnHitTraceBegin);
}

void UCombatComponent::OnHitTraceBegin()
{
	// Clear the HitActors array at the beginning of a new hit trace
	HitActors.Empty();

	GetWorld()->GetTimerManager().SetTimer(PrimaryHitTraceTimerHandle, this, &UCombatComponent::PrimaryHitTraceTick, 1.0f / 30.0f, true);

	if (bEnableSecondaryHitTrace)
	{
		GetWorld()->GetTimerManager().SetTimer(SecondaryHitTraceTimerHandle, this, &UCombatComponent::SecondaryHitTraceTick, 1.0f / 30.0f, true);
	}

}

void UCombatComponent::OnHitTraceEnd()
{
	// Clear the HitActors array at the end of a hit trace
	HitActors.Empty();

	StartHitTraceTick.RemoveAll(this);

	GetWorld()->GetTimerManager().ClearTimer(PrimaryHitTraceTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(SecondaryHitTraceTimerHandle);
}

void UCombatComponent::PrimaryHitTraceTick()
{
	// Check if the owner implements the IAttack interface
	AActor* OwnerActor = GetOwner();
	if (OwnerActor && OwnerActor->GetClass()->ImplementsInterface(UCombat::StaticClass()))
	{
		// Get the tracing locations from the IAttack interface
		FTracingLocation2V TracingLocation = ICombat::Execute_GetPrimaryTracingLocation(OwnerActor);

		// Perform the hit trace using the obtained tracing location
		PerformHitTrace(TracingLocation.StartLocation, TracingLocation.EndLocation);
	}
}

void UCombatComponent::SecondaryHitTraceTick()
{
	// Check if the owner implements the IAttack interface
	AActor* OwnerActor = GetOwner();
	if (OwnerActor && OwnerActor->GetClass()->ImplementsInterface(UCombat::StaticClass()))
	{
		// Get the tracing locations from the IAttack interface
		FTracingLocation2V TracingLocation = ICombat::Execute_GetSecondaryTracingLocation(GetOwner());

		// Perform the hit trace using the obtained tracing location
		PerformHitTrace(TracingLocation.StartLocation, TracingLocation.EndLocation);
	}

}

void UCombatComponent::PerformHitTrace(FVector Start, FVector End)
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
	const bool bHit = UKismetSystemLibrary::SphereTraceMultiForObjects(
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

	// If we hit something, process the results
	if (bHit)
	{
		OnHitTraceSuccess(HitResults);
	}
}

void UCombatComponent::OnHitTraceSuccess_Implementation(const TArray<FHitResult>& HitResults)
{

	for (auto Hit : HitResults)
	{

		bool bHitActorValid
		{
			!Hit.GetActor() || HitActors.Contains(Hit.GetActor()) ||
			!Hit.GetActor()->GetClass()->ImplementsInterface(UDamageable::StaticClass())
		};

		if (bHitActorValid) break;


		HitActors.AddUnique(Hit.GetActor());
		FDamageInfo ThisAttackDamageInfo = CurrentDamageInfo;
		
		if (IDamageable* D = Cast<IDamageable>(Hit.GetActor())) 
		{
			ExecuteHitImpact(Hit.ImpactPoint);
			bool bTakeDamage = D->TakeDamage(GetOwner(),ThisAttackDamageInfo, Hit.ImpactPoint);
		}
	}
}

void UCombatComponent::ExecuteHitImpact(FVector ImpactPoint)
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


// =============================================================================================================
// -----------------Helper Functions-----------------
// =============================================================================================================


float UCombatComponent::GetHitDirection(const FVector& ImpactPoint) const
{
	// Get Hit Direction Location form Impact Point and Owner Location
	/*
	FVector ToHitDirection{FVector::ZeroVector};

	FVector OwnerLocation = GetOwner()->GetActorLocation();

	ImpactPoint.Z = OwnerLocation.Z; // Align the Z coordinate with the owner's location

	ToHitDirection = (ImpactPoint - OwnerLocation).GetSafeNormal();
	


	// Get Angle with Direction Vector

	float Angle{0.0f};

	FVector ForwardVector = GetOwner()->GetActorForwardVector();

	float DeltaAngle = FVector::DotProduct(ForwardVector, ToHitDirection);

	Angle = FMath::RadiansToDegrees(FMath::Acos(DeltaAngle)); // Convert to degrees

	
	// Return Angle based on forward vector of owner

	FVector Delta = FVector::CrossProduct(ForwardVector, ToHitDirection);

	if (Delta.Z > 0) { Angle = -Angle; }

	return Angle;
	*/
	const AActor* Owner = GetOwner();
	if (!Owner)
	{
		return 0.f;
	}

	// Impact point relative to the actor: X = forward, Y = right
	const FVector LocalHit =
		Owner->GetActorTransform().InverseTransformPositionNoScale(ImpactPoint);

	// Range -180..180, positive = right, negative = left
	return FMath::RadiansToDegrees(FMath::Atan2(LocalHit.Y, LocalHit.X));
}

FName UCombatComponent::GetHitDirectionNameByAngle(float Angle)
{
	// Determine the hit direction based on the angle
	if (Angle >= -45.0f && Angle <= 45.0f)
	{
		return FName("FWD");
	}
	else if (Angle > 45.0f && Angle < 135.0f)
	{
		return FName("Right");
	}
	else if (Angle < -45.0f && Angle > -135.0f)
	{
		return FName("Left");
	}
	else
	{
		return FName("BWD");
	}
}

FVector UCombatComponent::GetGroundLocation(TArray<AActor*> IgnoredActors)
{
	FVector OwnerLocation = GetOwner()->GetActorLocation();

	FVector FarBottomLocation = OwnerLocation + FVector(0.f, 0.f, -999999.f);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic));

	FHitResult HitResults;

	UKismetSystemLibrary::LineTraceSingleForObjects(
		GetWorld(),
		OwnerLocation,
		FarBottomLocation,
		ObjectTypes,
		false,
		IgnoredActors,
		EDrawDebugTrace::None,
		HitResults,
		true
	);

	return HitResults.ImpactPoint;


}

FVector UCombatComponent::GetPushToLocation(float Distance)
{
	if (!OwningCharacter) return FVector::ZeroVector;
	
	FVector Location = OwningCharacter->GetActorLocation();
	if (Distance <= 0.f) return Location;
	
	const FVector Direction = OwningCharacter->GetLastMovementInputVector();
	
	if (Direction == FVector(0.f, 0.f, 0.f))
	{
		Location = Location + (OwningCharacter->GetActorForwardVector() * Distance);
	}
	return Location + (Direction * Distance);
}

FVector UCombatComponent::GetFurthestValidLocationAlongRoute(FVector Start, FVector End)
{
	if (!OwningCharacter) return Start;
	
	const FVector Direction = UKismetMathLibrary::GetDirectionUnitVector(Start, End);
	
	const float CapsuleDiameter = OwningCharacter->GetCapsuleComponent()->GetScaledCapsuleRadius() * 2;
	
	int32 CapsuleCount = FVector::Dist(Start, End) / CapsuleDiameter;
	
	
	for (int i = 0; i < CapsuleCount; i++)
	{
		FVector CurCapsuleLocation = ((CapsuleCount - i) * Direction * CapsuleDiameter) + Start;

		TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypeQuery;
		ObjectTypeQuery.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
		ObjectTypeQuery.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));
		ObjectTypeQuery.Add(UEngineTypes::ConvertToObjectType(ECC_PhysicsBody));
		ObjectTypeQuery.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic));
		
		TArray<AActor*> ActorsToIgnore;
		TArray<FHitResult> OutHits;
		
		UKismetSystemLibrary::CapsuleTraceMultiForObjects(
			GetWorld(),
			CurCapsuleLocation,
			CurCapsuleLocation,
			OwningCharacter->GetCapsuleComponent()->GetScaledCapsuleRadius(),
			OwningCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight(),
			ObjectTypeQuery,
			false,
			ActorsToIgnore,
			EDrawDebugTrace::None,
			OutHits,
			true
			);
		
		if (IsValidPushLocation(CurCapsuleLocation, OutHits))
		{
			return CurCapsuleLocation;
		}
	}
	return Start;
}

bool UCombatComponent::IsValidPushLocation(FVector Location, TArray<FHitResult> Hits)
{
	TArray<AActor*> ActorsToIgnore;
	FHitResult OutHit;
	
	bool bHit = UKismetSystemLibrary::LineTraceSingle(
		GetWorld(),
		Location,
		FVector(Location.X, Location.Y, Location.Z - 500),
		TraceTypeQuery1,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		OutHit,
		true
		);
	
	if (!bHit) return false;
	
	if (Hits.IsEmpty()) return true;
	
	for (auto HitResult : Hits)
	{
		if (HitResult.GetComponent()->GetCollisionResponseToChannel(ECC_Pawn) == ECR_Block)
		{
			return false;
		}
	}
	return true;
}

void UCombatComponent::RotateToTarget(FVector Target)
{
	if (!GetOwner()) return;
	
	const FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(GetOwner()->GetActorLocation(), Target);
	GetOwner()->SetActorRotation(TargetRotation);
}

ABaseAOE* UCombatComponent::InitAOE(bool bTrigger, UAOE_Defination* AOE)
{
	if (!AOE) return nullptr;
	
	return nullptr;
}
