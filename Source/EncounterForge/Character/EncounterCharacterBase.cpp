// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterCharacterBase.h"
#include "EncounterForge\Components\DamageableComponent.h"
#include "EncounterForge\Components\AttackComponent.h"



// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================


AEncounterCharacterBase::AEncounterCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//Create Components
	DamageableComponent = CreateDefaultSubobject<UDamageableComponent>(TEXT("DamageableComponent"));
	AttackComponent = CreateDefaultSubobject<UAttackComponent>(TEXT("AttackComponent"));




}


void AEncounterCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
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
