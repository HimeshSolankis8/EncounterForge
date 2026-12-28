// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EncounterForge/Combat/Combat.h"
#include "EncounterForge/Combat/Damageable/Damageable.h"
#include "Components/TimelineComponent.h"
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
	
	/**
	* COMPONENTS
	*/
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UDamageableComponent* DamageableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UCombatComponent* CombatComponent;


private: // Character Push

	UPROPERTY(VisibleAnywhere, Category = "Character Push")
	TObjectPtr<UTimelineComponent> PushCharacterTimeline;
	
	UPROPERTY(EditAnywhere, Category = "Character Push")
	TObjectPtr<UCurveFloat> Curve;
	
	void ApplyPlayRate(float Time);
	
	UFUNCTION()
	void HandlePushChrUpdate(float Alpha);
	
	UFUNCTION()
	void HandlePushChrFinished();
	
	FVector PushStartLocation;
	FVector PushEndLocation;
	
public:

	UPROPERTY(EditAnywhere, Category = "Combat")
	ETeamType MyTeam = ETeamType::ETT_A;
	
	UFUNCTION(BlueprintPure, Category = "Components")
	FORCEINLINE UDamageableComponent* GetDamageable() const { return DamageableComponent; }
	
	UFUNCTION(BlueprintPure, Category = "Components")
	FORCEINLINE UCombatComponent* GetCombat() const { return CombatComponent; }
	
	UFUNCTION(BlueprintCallable)
	void PushCharacter(FVector Start, FVector End, float Time);
	
	UPROPERTY(BlueprintAssignable)
	FOnPushCharacterFinished OnPushCharacterFinished;
    	
	
	
protected: // Delegate Functions
	
	UFUNCTION()
	virtual void HandleOnHealthChanged(float Percentage);

	UFUNCTION()
	virtual void HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint);

	UFUNCTION()
	virtual void HandleOnDead();



public: // Interface Implementations
	
	//========================================================
	/**
	* Damageable Interface 
	*/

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
	/**
	* Combat Interface
	*/


	virtual ETeamType GetTeam_Implementation() override;

	virtual void OnDeathEnd_Implementation() override;






};
