// Fill out your copyright notice in the Description page of Project Settings.


#include "AttackComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"


// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================

// Sets default values for this component's properties
UAttackComponent::UAttackComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAttackComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

// =============================================================================================================
// -----------------Stamina Features-----------------
// =============================================================================================================

float UAttackComponent::IncreaseStamina(float Amount)
{
	if (Amount <= 0.0f) return Stamina;

	// Calculate the new stamina value
	float NewStamina = Stamina + Amount;

	// Clamp the stamina value to ensure it doesn't exceed MaxStamina
	Stamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	NewStamina = 0.0f;

	// Broadcast the stamina change event
	OnStaminaChanged.Broadcast(GetStamina());

	return Stamina;
}

float UAttackComponent::DecreaseStamina(float Amount)
{
	if (Stamina <= 0.0f || Amount <= 0.0f) return Stamina;

	// Calculate the new stamina value
	float NewStamina = Stamina - Amount;

	// Clamp the stamina value to ensure it doesn't go below 0
	Stamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	NewStamina = 0.0f;

	// Broadcast the stamina change event
	OnStaminaChanged.Broadcast(GetStamina());

	return Stamina;
}

bool UAttackComponent::UseStamina(float Amount)
{
	if (!HasEnoughStamina(Amount)) return false;

	DecreaseStamina(Amount);

	StartStaminaRegenDelayTimer();

	return true;
}

/**
*  Stamina Regeneration Timer Setup
*/

void UAttackComponent::OnStaminaRegenTimerTick()
{
	// If stamina is already at or above max, stop the timer
	if (Stamina >= MaxStamina) StopStaminaRegenTimers();

	// Increase stamina based on the regeneration rate
	IncreaseStamina(StaminaRegenRate());

}

void UAttackComponent::StartStaminaRegenTimer()
{
	// Start the stamina regeneration timer
	GetWorld()->GetTimerManager().SetTimer(StaminaRegenTimerHandle, this, &UAttackComponent::OnStaminaRegenTimerTick, 1.0f / 30.0f, true);
}

void UAttackComponent::StopStaminaRegenTimers()
{
	// Stop the stamina regeneration timer
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenTimerHandle);

	// Stop the stamina regeneration delay timer if it's running
	GetWorld()->GetTimerManager().ClearTimer(StaminaRegenDelayTimerHandle);
}

void UAttackComponent::StartStaminaRegenDelayTimer()
{
	// Stop the stamina regeneration timer if it's running
	StopStaminaRegenTimers();

	// Start the stamina regeneration delay timer
	GetWorld()->GetTimerManager().SetTimer(StaminaRegenDelayTimerHandle, this, &UAttackComponent::StartStaminaRegenTimer, StaminaRegenDelay, false);
}
