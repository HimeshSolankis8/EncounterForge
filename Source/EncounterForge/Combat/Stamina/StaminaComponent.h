// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaChanged, float, Percentage);


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

	// Variables
	float Stamina = 100.0f;
	
	// Functions
	void OnStaminaRegenTimerTick();
	
	float IncreaseStamina(float Amount);
	float DecreaseStamina(float Amount);
	
	FORCEINLINE float StaminaRegenRate() const { return StaminaRegeneratePerSecond / 30.0f; }
	
	// Timers for stamina regeneration
	FTimerHandle StaminaRegenTimerHandle;
	FTimerHandle StaminaRegenDelayTimerHandle;
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float MaxStamina = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaRegeneratePerSecond = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaRegenDelay = 2.0f;
	
	UPROPERTY(BlueprintAssignable, Category = "Stamina")
	FOnStaminaChanged OnStaminaChanged;

	// Timer Functions
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StartStaminaRegenTimer();

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StopStaminaRegenTimers();

	
	// Helper Functions
	UFUNCTION(BlueprintPure, Category = "Stamina")
	FORCEINLINE float GetStamina() const { return Stamina / MaxStamina; }
	
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	bool UseStamina(float StaminaCost);
	
	
protected:
	
	void StartStaminaRegenDelayTimer();
	
	
};
