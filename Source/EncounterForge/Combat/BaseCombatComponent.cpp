// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCombatComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "EncounterForge/Combat/Combat.h"
#include "EncounterForge/Combat/Damageable/Damageable.h"
#include "Kismet/KismetSystemLibrary.h"


// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================

// Sets default values for this component's properties
UBaseCombatComponent::UBaseCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBaseCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UBaseCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}









// =============================================================================================================
// -----------------Stamina Features-----------------
// =============================================================================================================

float UBaseCombatComponent::IncreaseStamina(float Amount)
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

float UBaseCombatComponent::DecreaseStamina(float Amount)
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

bool UBaseCombatComponent::UseStamina(float Amount)
{
	if (!HasEnoughStamina(Amount)) return false;

	DecreaseStamina(Amount);

	StartStaminaRegenDelayTimer();

	return true;
}


/**
*  Stamina Regeneration Timer Setup
*/

void UBaseCombatComponent::OnStaminaRegenTimerTick()
{
	// If stamina is already at or above max, stop the timer
	if (Stamina >= MaxStamina) StopStaminaRegenTimers();

	// Increase stamina based on the regeneration rate
	IncreaseStamina(StaminaRegenRate());

}

void UBaseCombatComponent::StartStaminaRegenTimer()
{
	// Start the stamina regeneration timer
	GetWorld()->GetTimerManager().SetTimer(StaminaRegenTimerHandle, this, &UBaseCombatComponent::OnStaminaRegenTimerTick, 1.0f / 30.0f, true);
}

void UBaseCombatComponent::StopStaminaRegenTimers()
{
	// Stop the stamina regeneration timer
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);

	// Stop the stamina regeneration delay timer if it's running
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenDelayTimerHandle);
}

void UBaseCombatComponent::StartStaminaRegenDelayTimer()
{
	// Stop the stamina regeneration timer if it's running
	StopStaminaRegenTimers();

	// Start the stamina regeneration delay timer
	GetWorld()->GetTimerManager().SetTimer(StaminaRegenDelayTimerHandle, this, &UBaseCombatComponent::StartStaminaRegenTimer, StaminaRegenDelay, false);
}






// =============================================================================================================
// -----------------Hit Trace Features-----------------
// =============================================================================================================

void UBaseCombatComponent::InitializeAttackObject(const FDamageInfo DamageInfo)
{
	CurrentDamageInfo = DamageInfo;
	OnHitTraceTick.AddDynamic(this, &UBaseCombatComponent::OnHitTraceBegin);
}

void UBaseCombatComponent::OnHitTraceBegin()
{
	// Clear the HitActors array at the beginning of a new hit trace
	HitActors.Empty();

	GetWorld()->GetTimerManager().SetTimer(PrimaryHitTraceTimerHandle, this, &UBaseCombatComponent::PrimaryHitTraceTick, 1.0f / 30.0f, true);

	if (bEnableSecondaryHitTrace)
	{
		GetWorld()->GetTimerManager().SetTimer(SecondaryHitTraceTimerHandle, this, &UBaseCombatComponent::SecondaryHitTraceTick, 1.0f / 30.0f, true);
	}

}

void UBaseCombatComponent::OnHitTraceEnd()
{
	// Clear the HitActors array at the end of a hit trace
	HitActors.Empty();

	OnHitTraceTick.RemoveAll(this);

	GetWorld()->GetTimerManager().ClearTimer(PrimaryHitTraceTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(SecondaryHitTraceTimerHandle);
}

void UBaseCombatComponent::PrimaryHitTraceTick()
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

void UBaseCombatComponent::SecondaryHitTraceTick()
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

void UBaseCombatComponent::PerformHitTrace(FVector Start, FVector End)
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

void UBaseCombatComponent::OnHitTraceSuccess_Implementation(const TArray<FHitResult>& HitResults)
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
		ThisAttackDamageInfo.ImpactPoint = Hit.ImpactPoint;


		if (IDamageable* D = Cast<IDamageable>(Hit.GetActor())) 
		{
			bool bTakeDamage = D->TakeDamage(ThisAttackDamageInfo);
		}
	}
}


// =============================================================================================================
// -----------------Helper Functions-----------------
// =============================================================================================================



float UBaseCombatComponent::GetHitDirection(const FVector& ImpactPoint) const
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

FName UBaseCombatComponent::GetHitDirectionNameByAngle(float Angle)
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

FVector UBaseCombatComponent::GetGroundLocation(TArray<AActor*> IgnoredActors)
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