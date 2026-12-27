// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DamageInfo.h"
#include "UObject/Interface.h"
#include "Damageable.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UDamageable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ENCOUNTERFORGE_API IDamageable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	UFUNCTION()
	virtual bool TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint) = 0;


	UFUNCTION()
	virtual void SetShouldInterrupt(bool bInShouldInterrupt) = 0;


	UFUNCTION()
	virtual void SetShouldInvincible(bool bInShouldInvincible) = 0;


	UFUNCTION()
	virtual float GetHealth() const = 0;


	UFUNCTION()
	virtual bool IsDead() const = 0;



};
