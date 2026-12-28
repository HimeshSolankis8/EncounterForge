// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterCharacterBase.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "EncounterForge/Combat/CombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimInstance.h"



// =============================================================================================================
// -----------------Defaults/BeginPlay-----------------
// =============================================================================================================


AEncounterCharacterBase::AEncounterCharacterBase()
{
	//Create Components
	DamageableComponent = CreateDefaultSubobject<UDamageableComponent>(TEXT("DamageableComponent"));
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
	PushCharacterTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("PushCharacterTimeline"));
	
	
	
	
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
	return;
}

// =============================================================================================================
// -----------------Push Character-----------------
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

void AEncounterCharacterBase::HandlePushChrUpdate(float Alpha)
{
	const FVector NewLocation = FMath::Lerp(PushStartLocation, PushEndLocation, Alpha);
	SetActorLocation(NewLocation);
}

void AEncounterCharacterBase::HandlePushChrFinished()
{
	OnPushCharacterFinished.Broadcast();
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