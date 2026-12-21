// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EncounterForge/Combat/Combat.h"
#include "EncounterForge/Combat/Damageable/IDamageable.h"
#include "EncounterCharacterBase.generated.h"

UCLASS()
class ENCOUNTERFORGE_API AEncounterCharacterBase : public ACharacter, public ICombat, public IIDamageable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEncounterCharacterBase();
	 
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	/**
	* COMPONENTS
	*/
	

	UPROPERTY()
	class UDamageableComponent* DamageableComponent;

	


public:


	UPROPERTY(EditAnywhere, Category = "Combat")
	ETeamType MyTeam = ETeamType::ETT_A;


	UFUNCTION(BlueprintPure, Category = "Components")
	FORCEINLINE UDamageableComponent* GetDamageable() const { return DamageableComponent; }

	// Damageable Component Delegate Event Handlers
	UFUNCTION(BlueprintNativeEvent)
	void HandleOnHealthChanged(float Percentage);
	virtual void HandleOnHealthChanged_Implementation(float Percentage);

	UFUNCTION(BlueprintNativeEvent)
	void HandleOnHitReceived(FVector ImpactPoint);
	virtual void HandleOnHitReceived_Implementation(FVector ImpactPoint);

	UFUNCTION(BlueprintNativeEvent)
	void HandleOnDead();
	virtual void HandleOnDead_Implementation();


public: // Interface Implementations
	
	//=========================================================================================================================
	/**
	* Damageable Interface 
	*/

	// This function will be called when the character takes damage
	virtual bool ITakeDamage_Implementation(const FDamageInfo& DamageInfo) override;

	// Returns the current health percentage of the character
	virtual float GetHealth_Implementation() const override;

	// Returns true if the character is dead, false otherwise
	virtual bool IsDead_Implementation() const override;

	// Sets whether the character should be interrupted when taking damage and whether it should be invincible
	virtual void SetShouldInterrupt_Implementation(bool bInShouldInterrupt) override;

	virtual void SetShouldInvincible_Implementation(bool bInShouldInvincible) override;



	//=========================================================================================================================
	/**
	* Attack Interface
	*/


	virtual ETeamType GetTeam_Implementation() override;

	virtual void OnDeathEnd_Implementation() override;






};
