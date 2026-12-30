// Fill out your copyright notice in the Description page of Project Settings.


#include "StaminaComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

bool UStaminaComponent::UseStamina(float StaminaCost)
{
	if (Stamina < StaminaCost) return false;

	DecreaseStamina(StaminaCost);
	StartStaminaRegenDelayTimer();

	return true;
}

void UStaminaComponent::StartStaminaRegenTimer()
{
	GetWorld()->GetTimerManager().SetTimer
		(StaminaRegenTimerHandle, this, &ThisClass::OnStaminaRegenTimerTick, 1.0f / 30.0f, true);
}

void UStaminaComponent::StopStaminaRegenTimers()
{
	// Stop the stamina regeneration timer
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);

	// Stop the stamina regeneration delay timer if it's running
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenDelayTimerHandle);
}

void UStaminaComponent::OnStaminaRegenTimerTick()
{
	// If stamina is already at or above max, stop the timer
	if (Stamina >= MaxStamina) StopStaminaRegenTimers();

	// Increase stamina based on the regeneration rate
	IncreaseStamina(StaminaRegenRate());
}

float UStaminaComponent::IncreaseStamina(float Amount)
{
	if (Amount <= 0.0f) return Stamina;

	// Calculate the new stamina value
	float NewStamina = Stamina + Amount;

	// Clamp the stamina value to ensure it doesn't exceed MaxStamina
	Stamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	
	// Broadcast the stamina change event
	OnStaminaChanged.Broadcast(GetStamina());

	return Stamina;
}

float UStaminaComponent::DecreaseStamina(float Amount)
{
	if (Amount <= 0.0f) return Stamina;

	// Calculate the new stamina value
	float NewStamina = Stamina - Amount;

	// Clamp the stamina value to ensure it doesn't exceed MaxStamina
	Stamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	
	// Broadcast the stamina change event
	OnStaminaChanged.Broadcast(GetStamina());

	return Stamina;
}

void UStaminaComponent::StartStaminaRegenDelayTimer()
{
	// Stop the stamina regeneration timer if it's running
	StopStaminaRegenTimers();

	// Start the stamina regeneration delay timer
	GetWorld()->GetTimerManager().SetTimer
		(StaminaRegenDelayTimerHandle, this, &ThisClass::StartStaminaRegenTimer, StaminaRegenDelay, false);
}


