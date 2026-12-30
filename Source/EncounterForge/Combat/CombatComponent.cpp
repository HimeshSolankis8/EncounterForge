// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"

#include "Kismet/KismetSystemLibrary.h"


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

FVector UCombatComponent::GetGroundLocation(FVector Location, TArray<AActor*> IgnoredActors)
{
	FVector FarBottomLocation = Location + FVector(0.f, 0.f, -200.f);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldStatic));
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_WorldDynamic));

	FHitResult HitResults;

	UKismetSystemLibrary::LineTraceSingleForObjects(
		GetWorld(),
		Location,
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
