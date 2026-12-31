// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageInfo.h"
#include "DamageableComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, Percentage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHitReceived, bool, bShouldKnockback, FVector, ImpactPoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDead);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ENCOUNTERFORGE_API UDamageableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnHitReceived OnHitReceived;
	
	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnDead OnDead;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;


private:
	
	float Health = 100.0f;

	bool bIsDead = false;
	
	bool bShouldInterrupt = true;

	bool bIsInvincible = false;

	


public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxHealth = 100.0f;

	UFUNCTION(BlueprintPure)
	FORCEINLINE float GetHealth() const { return Health/MaxHealth; }
	
	UFUNCTION(BlueprintPure)
	FORCEINLINE bool IsDead() const { return bIsDead; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetShouldInterrupt(bool bCanInterrupt) { bShouldInterrupt = bCanInterrupt; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetShouldInvincible(bool bShouldInvincible) { bIsInvincible = bShouldInvincible; }
	
	bool CanReceiveDamage() const;

	UFUNCTION(BlueprintCallable)
	bool TakeDamage(AActor* DamageCauser, const struct FDamageInfo& DamageInfo, FVector ImpactPoint);

	UFUNCTION(BlueprintCallable)
	float DecreaseHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	float IncreaseHealth(float Amount);
	
	UFUNCTION(BlueprintCallable, Category = "Helper")
	float GetHitDirection(const FVector& ImpactPoint) const;

	UFUNCTION(BlueprintCallable, Category = "Helper")
	FName GetHitDirectionNameByAngle(float Angle);
	
};
