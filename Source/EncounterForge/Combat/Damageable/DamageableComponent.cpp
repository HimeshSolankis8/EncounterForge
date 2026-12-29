// Fill out your copyright notice in the Description page of Project Settings.


#include "DamageableComponent.h"

// Sets default values for this component's properties
UDamageableComponent::UDamageableComponent()
{}

void UDamageableComponent::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	
}

//======================================================================================================================================================

bool UDamageableComponent::TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint)
{
	// If the actor is dead or invincible, it cannot take damage
	if (bIsDead || bIsInvincible) return false;

	// if Receiver can Block this Coming Attack then do this all
	if (bIsBlocking && DamageInfo.bCanBeBlocked)
	{
		OnBlocking.Broadcast(DamageInfo.bCanBeParried, DamageCauser);

		DecreasePoise(DamageInfo.DamageAmount * 0.3f);

		if (Poise <= 0.0f) 
		{

			bIsBlocking = false;

			OnPoiseCracked.Broadcast();

			return true;
	
		}
		return false;
	}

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

float UDamageableComponent::DecreasePoise(float Amount)
{
	if (bIsBlocking && Amount > 0.0f)
	{
		Poise = FMath::Clamp(Poise - Amount, 0.0f, MaxPoise);

		return Poise;
	}
	return Poise;
}

float UDamageableComponent::IncreasePoise(float Amount)
{
	if (bIsBlocking && Amount > 0.0f)
	{
		Poise = FMath::Clamp(Poise + Amount, 0.0f, MaxPoise);

		return Poise;
	}
	return Poise;
}
