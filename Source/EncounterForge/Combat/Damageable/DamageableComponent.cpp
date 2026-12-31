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

float UDamageableComponent::GetHitDirection(const FVector& ImpactPoint) const
{
	if (!GetOwner()) return 0.f;
	
	// Impact point relative to the actor: X = forward, Y = right
	const FVector LocalHit =
		GetOwner()->GetActorTransform().InverseTransformPositionNoScale(ImpactPoint);

	// Range -180..180, positive = right, negative = left
	return FMath::RadiansToDegrees(FMath::Atan2(LocalHit.Y, LocalHit.X));
}

FName UDamageableComponent::GetHitDirectionNameByAngle(float Angle)
{
	// Determine the hit direction based on the angle
	if (Angle >= -45.0f && Angle <= 45.0f)
	{
		return FName("FWD");
	}
	if (Angle > 45.0f && Angle < 135.0f)
	{
		return FName("Right");
	}
	if (Angle < -45.0f && Angle > -135.0f)
	{
		return FName("Left");
	}
	return FName("BWD");
}
