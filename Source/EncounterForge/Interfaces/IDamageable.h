// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/DataStructures/DamageInfo.h"
#include "UObject/Interface.h"
#include "IDamageable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI, Blueprintable)
class UIDamageable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ENCOUNTERFORGE_API IIDamageable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
	bool ITakeDamage(const FDamageInfo& DamageInfo);
	
	// Default implementation of the interface function
	virtual bool ITakeDamage_Implementation(const FDamageInfo& DamageInfo) { return false; }


	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
	void SetShouldInterrupt(bool bInShouldInterrupt);

	virtual void SetShouldInterrupt_Implementation(bool bInShouldInterrupt) {}


	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
	void SetShouldInvincible(bool bInShouldInvincible);

	virtual void SetShouldInvincible_Implementation(bool bInShouldInvincible) {}


	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
	float GetHealth() const;

	virtual float GetHealth_Implementation() const { return 0.0f; }


	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damageable")
	bool IsDead() const;

	virtual bool IsDead_Implementation() const { return false; }


};
