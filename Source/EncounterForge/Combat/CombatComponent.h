// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterCharacterBase.h"
#include "Components/ActorComponent.h"
#include "EncounterForge/Combat/Damageable/DamageInfo.h"
#include "CombatComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaChanged, float, Percentage);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FStartHitTraceTick);

class UNiagaraSystem;
class UParticleSystem;
class USoundBase;
class ABaseAOE;
class UAOE_Defination;

UCLASS()
class ENCOUNTERFORGE_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCombatComponent();
	
	virtual void BeginPlay() override;
	
private:
	AEncounterCharacterBase* OwningCharacter;
	
	
	

public: // Stamina

	UPROPERTY(BlueprintAssignable, Category = "Stamina")
	FOnStaminaChanged OnStaminaChanged;

	UPROPERTY()
	float Stamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float MaxStamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaRegeneratePerSecond = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaRegenDelay = 2.0f;

	// Timers for stamina regeneration
	FTimerHandle StaminaRegenTimerHandle;

	FTimerHandle StaminaRegenDelayTimerHandle;


	UFUNCTION(Category = "Stamina")
	void OnStaminaRegenTimerTick();

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StartStaminaRegenTimer();

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StopStaminaRegenTimers();

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StartStaminaRegenDelayTimer();

	// Function to modify stamina
	UFUNCTION(BlueprintPure, Category = "Stamina")
	FORCEINLINE float GetStamina() const { return Stamina / MaxStamina; }

	UFUNCTION(BlueprintPure, Category = "Stamina")
	FORCEINLINE bool HasEnoughStamina(float StaminaCost) const { return Stamina >= StaminaCost; }

	UFUNCTION()
	FORCEINLINE float StaminaRegenRate() { return StaminaRegeneratePerSecond / 30.0f; }

	UFUNCTION()
	float IncreaseStamina(float Amount);

	UFUNCTION()
	float DecreaseStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	bool UseStamina(float Amount);

public: // Hit Traces

	// Timer for Hit traces for Melee Attacks, also  consider double Melee.
	FTimerHandle PrimaryHitTraceTimerHandle;
	FTimerHandle SecondaryHitTraceTimerHandle;

	UFUNCTION(BlueprintCallable, Category = "Hit Trace")
	void OnHitTraceBegin();

	UFUNCTION(BlueprintCallable, Category = "Hit Trace")
	void OnHitTraceEnd();

	UFUNCTION()
	void PrimaryHitTraceTick();

	UFUNCTION()
	void SecondaryHitTraceTick();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Hit Trace")
	void OnHitTraceSuccess(const TArray<FHitResult>& HitResults);

	virtual void OnHitTraceSuccess_Implementation(const TArray<FHitResult>& HitResults);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit Trace")
	bool bEnableSecondaryHitTrace = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit Trace")
	float HitTraceRadius = 20.0f;

	UFUNCTION()
	void InitializeAttackObject(const FDamageInfo DamageInfo);

	UPROPERTY(BlueprintCallable, BlueprintAssignable, Category = "Hit Trace")
	FStartHitTraceTick StartHitTraceTick;

	void ExecuteHitImpact(FVector ImpactPoint);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hit Trace")
	TObjectPtr<UParticleSystem> HitImpactParticle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Hit Trace")
	TObjectPtr<UNiagaraSystem> HitImpactNiagara;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit Trace")
	TObjectPtr<USoundBase> HitImpactSound;

public: // Helper

	// Store hit actors to prevent multiple hits on the same actor during a single attack
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Hit Trace")
	TArray<AActor*> HitActors;

	UPROPERTY(BlueprintReadOnly, Category = "Hit Trace")
	FDamageInfo CurrentDamageInfo{};

	UFUNCTION()
	void PerformHitTrace(FVector Start, FVector End);

	UFUNCTION(BlueprintCallable, Category = "Helper")
	float GetHitDirection(const FVector& ImpactPoint) const;

	UFUNCTION(BlueprintCallable, Category = "Helper")
	FName GetHitDirectionNameByAngle(float Angle);

	UFUNCTION(BlueprintCallable, Category = "Helper")
	FVector GetGroundLocation(TArray<AActor*> IgnoredActors);

public: // Combat Logics
	
	FVector GetPushToLocation(float Distance);
	
	FVector GetFurthestValidLocationAlongRoute(FVector Start, FVector End);
	
	bool IsValidPushLocation(FVector Location, TArray<FHitResult> Hits);
	
	void RotateToTarget(FVector Target);

	ABaseAOE* InitAOE(bool bTrigger, UAOE_Defination* AOE);
	
};
