// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterCharacterBase.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "EncounterForge/Combat/CombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimInstance.h"
#include "Defense/BlockComponent.h"
#include "HitDetection/HitDetectionComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Stamina/StaminaComponent.h"


// =============================================================================================================
// -----------------Defaults/BeginPlay-----------------
// =============================================================================================================


AEncounterCharacterBase::AEncounterCharacterBase()
{
	//Create Components
	DamageableComponent = CreateDefaultSubobject<UDamageableComponent>(TEXT("DamageableComponent"));
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
	PushCharacterTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("PushCharacterTimeline"));
	HitDetectionComponent = CreateDefaultSubobject<UHitDetectionComponent>(TEXT("HitDetectionComponent"));
	StaminaComponent = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComponent"));
}

void AEncounterCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	if (DamageableComponent)
	{
		// Bind the delegate events to the corresponding event handlers in this class
		DamageableComponent->OnHealthChanged.AddDynamic(this, &AEncounterCharacterBase::HandleOnHealthChanged);
		DamageableComponent->OnHitReceived.AddDynamic(this, &AEncounterCharacterBase::HandleOnHitReceived);
		DamageableComponent->OnDead.AddDynamic(this, &AEncounterCharacterBase::HandleOnDead);
	}

	if (HitDetectionComponent)
	{
		HitDetectionComponent->HitDetectionComplete.AddDynamic(this, &AEncounterCharacterBase::HandleOnHitDetectionCompleted);
	}
	
	if (Curve)
	{
		// Update Pin
		FOnTimelineFloat Update;
		Update.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(AEncounterCharacterBase, HandlePushChrUpdate));
		PushCharacterTimeline->AddInterpFloat(Curve, Update);
		
		// Finished Pin
		FOnTimelineEvent Finished;
		Finished.BindUFunction(this, GET_FUNCTION_NAME_CHECKED(AEncounterCharacterBase, HandlePushChrFinished));
		PushCharacterTimeline->SetTimelineFinishedFunc(Finished);
		
		PushCharacterTimeline->SetTimelineLengthMode(TL_LastKeyFrame);
	}
}


// =============================================================================================================
// -----------------Interface Implementations-----------------
// =============================================================================================================


/**
* Damageable Interface
*/

bool AEncounterCharacterBase::TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint)
{
	if (DamageableComponent)
	{
		return DamageableComponent->TakeDamage(DamageCauser, DamageInfo, ImpactPoint);
	}
	return false;
}

float AEncounterCharacterBase::GetHealth() const
{
	if (DamageableComponent)
	{
		return DamageableComponent->GetHealth();
	}
	return 0.0f;
}

bool AEncounterCharacterBase::IsDead() const
{
	if (DamageableComponent)
	{
		return DamageableComponent->IsDead();
	}
	return false;
}

void AEncounterCharacterBase::SetShouldInterrupt(bool bInShouldInterrupt)
{
	if (DamageableComponent)
	{
		DamageableComponent->SetShouldInterrupt(bInShouldInterrupt);
	}
}

void AEncounterCharacterBase::SetShouldInvincible(bool bInShouldInvincible)
{
	if (DamageableComponent)
	{
		DamageableComponent->SetShouldInvincible(bInShouldInvincible);
	}
}

/**
* Combat Interface
*/

ETeamType AEncounterCharacterBase::GetTeam_Implementation()
{
	return MyTeam;
}

void AEncounterCharacterBase::OnDeathEnd_Implementation()
{
}

// =============================================================================================================
// -----------------Push Character Logic-----------------
// =============================================================================================================

void AEncounterCharacterBase::PushCharacter(FVector Start, FVector End, float Time)
{
	PushStartLocation = Start;
	PushEndLocation = End;
	
	ApplyPlayRate(Time);
	
	PushCharacterTimeline->PlayFromStart();
}

void AEncounterCharacterBase::ApplyPlayRate(float Time)
{
	const float CurveLength = PushCharacterTimeline->GetTimelineLength();
	const float SafeDuration = FMath::Max(Time, 0.01f);  
	
	PushCharacterTimeline->SetPlayRate(CurveLength / SafeDuration);
}

void AEncounterCharacterBase::RotateToTarget(const FVector Target)
{
	const FRotator TargetRotation = UKismetMathLibrary::FindLookAtRotation(GetOwner()->GetActorLocation(), Target);
	GetOwner()->SetActorRotation(TargetRotation);
}

FVector AEncounterCharacterBase::GetPushToLocation(float Distance)
{
	FVector Location = GetActorLocation();
	if (Distance <= 0.f) return Location;
	
	const FVector Direction = GetLastMovementInputVector();
	
	if (Direction == FVector(0.f, 0.f, 0.f))
	{
		Location = Location + (GetActorForwardVector() * Distance);
	}
	return Location + (Direction * Distance);
}

void AEncounterCharacterBase::HandlePushChrUpdate(float Alpha)
{
	const FVector NewLocation = FMath::Lerp(PushStartLocation, PushEndLocation, Alpha);
	SetActorLocation(NewLocation);
}

void AEncounterCharacterBase::HandlePushChrFinished()
{
	OnPushCharacterFinished.Broadcast();
}

FVector AEncounterCharacterBase::GetFurthestValidLocationAlongRoute(FVector Start, FVector End)
{
	const FVector Direction = UKismetMathLibrary::GetDirectionUnitVector(Start, End);
	const float CapsuleDiameter = GetCapsuleComponent()->GetScaledCapsuleRadius() * 2;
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
			GetCapsuleComponent()->GetScaledCapsuleRadius(),
			GetCapsuleComponent()->GetScaledCapsuleHalfHeight(),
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

bool AEncounterCharacterBase::IsValidPushLocation(const FVector& Location, TArray<FHitResult> Hits) const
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

// =============================================================================================================
// -----------------Component Delegate Events-----------------
// =============================================================================================================

/**
* Damageable Component Delegate Event Handlers
*/

void AEncounterCharacterBase::HandleOnHealthChanged(float Percentage)
{
	// Handle health change event here
}

void AEncounterCharacterBase::HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint)
{
	// Handle hit received event here
}

void AEncounterCharacterBase::HandleOnDead()
{
	// Handle death event here
	GetCharacterMovement()->StopMovementImmediately();
	
	// Stop all montages when the character dies
	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		AnimInstance->StopAllMontages(0.0f);
	}

	// Disable character movement when dead and Give the character physics simulation to ragdoll
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetSimulatePhysics(true);
	
}

void AEncounterCharacterBase::HandleOnHitDetectionCompleted(bool bSuccess, TArray<FHitResult>& HitResults)
{
}
