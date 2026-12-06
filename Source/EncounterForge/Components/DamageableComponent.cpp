// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageableComponent.h"

// Sets default values for this component's properties
UDamageableComponent::UDamageableComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...

	Health = MaxHealth;


}


// Called when the game starts
void UDamageableComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UDamageableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}



//======================================================================================================================================================

bool UDamageableComponent::TakeDamage(const FDamageInfo& DamageInfo)
{
	// If the actor is dead or invincible, it cannot take damage
	if (bIsDead || bIsInvincible) return false;

	// Decrease health based on the damage amount
	Health = DecreaseHealth(DamageInfo.DamageAmount);

	// Check if the actor is dead after taking damage
	if (Health <= 0.0f)
	{
		// Broadcast the OnDead event and set the actor as dead
		bIsDead = true;
		OnDead.Broadcast();
	}	
	else
	{
		// Broadcast the OnHitReceived event if the actor is not dead and can be interrupted
		if (bShouldInterrupt || DamageInfo.CanInterrupt)
		{
			OnHitReceived.Broadcast(DamageInfo.ImpactPoint);
		}
	}

	return true;
}

float UDamageableComponent::DecreaseHealth(float Amount)
{
	if (Amount <= 0.0f || bIsDead || bIsInvincible) return Health;

	float NewHealth{0.0f};
	
	NewHealth = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);

	OnHealthChanged.Broadcast(Health / MaxHealth);
	

	return NewHealth;
}
