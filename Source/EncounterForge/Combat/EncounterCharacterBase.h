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
	
	void RagDollDeath() const;
	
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
	virtual void Handle_HitDetectedActor(const FHitResult& HitResults);
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UStaminaComponent* StaminaComponent;

	
public:
	UFUNCTION(BlueprintPure, Category = "Combat")
	FORCEINLINE UDamageableComponent* GetDamageable() const { return DamageableComponent; }
	
private: // Character Push Private
	
	FVector PushStartLocation;
	FVector PushEndLocation;
	
	UPROPERTY(VisibleAnywhere, Category = "Character Push")
	TObjectPtr<UTimelineComponent> PushCharacterTimeline;
	
	UPROPERTY(EditAnywhere, Category = "Character Push")
	TObjectPtr<UCurveFloat> Curve;
	
	void ApplyPlayRate(float Time) const;
	bool IsValidPushLocation(const FVector& Location, TArray<FHitResult> Hits) const;
	
	UFUNCTION()
	void HandlePushChrUpdate(float Alpha);
	
	UFUNCTION()
	void HandlePushChrFinished() const;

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
	
	virtual bool TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint) override;
	virtual float GetHealth() const override;
	virtual bool IsDead() const override;
	virtual void SetShouldInterrupt(bool bInShouldInterrupt) override;
	virtual void SetShouldInvincible(bool bInShouldInvincible) override;



	//========================================================
	// Combat Interface
	
	virtual ETeamType GetTeam_Implementation() override;
	virtual void OnDeathEnd_Implementation() override;






};
