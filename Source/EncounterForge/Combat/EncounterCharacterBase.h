// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

// Components
#include "Components/TimelineComponent.h"

// Interfaces
#include "EncounterForge/Combat/Combat.h"
#include "EncounterForge/Combat/Damageable/Damageable.h"

// Core
#include "GameFramework/Character.h"
#include "EncounterCharacterBase.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPushCharacterFinished);


UCLASS()
class ENCOUNTERFORGE_API AEncounterCharacterBase : public ACharacter, public ICombat, public IDamageable
{
	GENERATED_BODY()

public:
	AEncounterCharacterBase();
	 
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "Combat")
	ETeamType MyTeam = ETeamType::ETT_A;
	
	/**
	* COMPONENTS & Their Delegate Function Callbacks
	*/
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UDamageableComponent* DamageableComponent;
	
	UFUNCTION()
	virtual void HandleOnHealthChanged(float Percentage);
    
	UFUNCTION()
	virtual void HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint);
    
	UFUNCTION()
	virtual void HandleOnDead();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UHitDetectionComponent* HitDetectionComponent;
	
	UFUNCTION()
	virtual void HandleOnHitDetectionCompleted(bool bSuccess, TArray<FHitResult>& HitResults);
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UStaminaComponent* StaminaComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UCombatComponent* CombatComponent;
	
public:
	UFUNCTION(BlueprintPure, Category = "Combat")
	FORCEINLINE UDamageableComponent* GetDamageable() const { return DamageableComponent; }
	
	UFUNCTION(BlueprintPure, Category = "Combat")
	FORCEINLINE UCombatComponent* GetCombat() const { return CombatComponent; }
	
private: // Character Push Private
	
	FVector PushStartLocation;
	FVector PushEndLocation;
	
	UPROPERTY(VisibleAnywhere, Category = "Character Push")
	TObjectPtr<UTimelineComponent> PushCharacterTimeline;
	
	UPROPERTY(EditAnywhere, Category = "Character Push")
	TObjectPtr<UCurveFloat> Curve;
	
	void ApplyPlayRate(float Time);
	bool IsValidPushLocation(const FVector& Location, TArray<FHitResult> Hits) const;
	
	UFUNCTION()
	void HandlePushChrUpdate(float Alpha);
	
	UFUNCTION()
	void HandlePushChrFinished();

public: // Character Push Public
	
	UFUNCTION(BlueprintCallable)
	void PushCharacter(FVector Start, FVector End, float Time);
	
	UFUNCTION(BlueprintCallable)
	FVector GetPushToLocation(float Distance);
	
	UFUNCTION(BlueprintCallable)
	FVector GetFurthestValidLocationAlongRoute(FVector Start, FVector End);
	
	UFUNCTION(BlueprintCallable)
	void RotateToTarget(FVector Target);
	
	UPROPERTY(BlueprintAssignable)
	FOnPushCharacterFinished OnPushCharacterFinished;

public: // Interface Implementations
	
	//========================================================
	// Damageable Interface 
	
	// This function will be called when the character takes damage
	virtual bool TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint) override;

	// Returns the current health percentage of the character
	virtual float GetHealth() const override;

	// Returns true if the character is dead, false otherwise
	virtual bool IsDead() const override;

	// Sets whether the character should be interrupted when taking damage and whether it should be invincible
	virtual void SetShouldInterrupt(bool bInShouldInterrupt) override;
	virtual void SetShouldInvincible(bool bInShouldInvincible) override;



	//========================================================
	// Combat Interface
	
	virtual ETeamType GetTeam_Implementation() override;
	virtual void OnDeathEnd_Implementation() override;






};
