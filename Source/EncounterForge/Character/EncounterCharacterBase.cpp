// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterCharacterBase.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "EncounterForge/Combat/BaseCombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimInstance.h"



// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================


AEncounterCharacterBase::AEncounterCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//Create Components
	DamageableComponent = CreateDefaultSubobject<UDamageableComponent>(TEXT("DamageableComponent"));
	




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

	
}

// Called every frame
void AEncounterCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AEncounterCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}






// =============================================================================================================
// -----------------Interface Implementations-----------------
// =============================================================================================================


/**
* Damageable Interface
*/

bool AEncounterCharacterBase::ITakeDamage_Implementation(const FDamageInfo& DamageInfo)
{
	if (DamageableComponent)
	{
		return DamageableComponent->TakeDamage(DamageInfo);
	}
	return false;
}

float AEncounterCharacterBase::GetHealth_Implementation() const
{
	if (DamageableComponent)
	{
		return DamageableComponent->GetHealth();
	}
	return 0.0f;
}

bool AEncounterCharacterBase::IsDead_Implementation() const
{
	if (DamageableComponent)
	{
		return DamageableComponent->IsDead();
	}
	return false;
}

void AEncounterCharacterBase::SetShouldInterrupt_Implementation(bool bInShouldInterrupt)
{
	if (DamageableComponent)
	{
		DamageableComponent->SetShouldInterrupt(bInShouldInterrupt);
	}
}

void AEncounterCharacterBase::SetShouldInvincible_Implementation(bool bInShouldInvincible)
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
// -----------------Component Delegate Events-----------------
// =============================================================================================================

/**
* Damageable Component Delegate Event Handlers
*/

void AEncounterCharacterBase::HandleOnHealthChanged_Implementation(float Percentage)
{
	// Handle health change event here
	
}

void AEncounterCharacterBase::HandleOnHitReceived_Implementation(FVector ImpactPoint)
{
	// Handle hit received event here
	
}

void AEncounterCharacterBase::HandleOnDead_Implementation()
{
	// Handle death event here
	
	// Stop all montages when the character dies
	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		AnimInstance->StopAllMontages(0.0f);
	}

	// Disable character movement when dead and Give the character physics simulation to ragdoll
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->StopMovementImmediately();
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
	GetMesh()->SetSimulatePhysics(true);


}