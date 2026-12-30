// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageableComponent.h"

void UDamageableComponent::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	
}

//======================================================================================================================================================

bool UDamageableComponent::CanReceiveDamage() const
{
	if (bIsDead || bIsInvincible) return false;
	
	return true;
}

bool UDamageableComponent::TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint)
{
	if (!CanReceiveDamage()) return false;
	
	// Decrease health based on the damage amount
	DecreaseHealth(DamageInfo.DamageAmount);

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
		if (bShouldInterrupt || DamageInfo.bShouldForceInterrupt)
		{
			OnHitReceived.Broadcast(DamageInfo.bShouldknockback, ImpactPoint);
		}
	}

	return true;
}

float UDamageableComponent::DecreaseHealth(float Amount)
{
	if (Amount <= 0.0f || bIsDead || bIsInvincible) return Health;
	
	Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);

	OnHealthChanged.Broadcast(Health / MaxHealth);
	

	return Health;
}

float UDamageableComponent::IncreaseHealth(float Amount)
{
	if (Amount <= 0.0f || bIsDead || bIsInvincible) return Health;

	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);

	OnHealthChanged.Broadcast(Health / MaxHealth);

	return Health;
}
