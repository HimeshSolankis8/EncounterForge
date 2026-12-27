// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageInfo.h"
#include "DamageableComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, Percentage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHitReceived, bool, bShouldKnockback, FVector, ImpactPoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBlocking, bool, bCanBeParried, AActor*, DamageCauser);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDead);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPoiseCracked);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ENCOUNTERFORGE_API UDamageableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDamageableComponent();

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnHitReceived OnHitReceived;

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnBlocking OnBlocking;

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnPoiseCracked OnPoiseCracked;

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnDead OnDead;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;


private:

	UPROPERTY()
	float Health = 100.0f;

	UPROPERTY()
	bool bIsDead = false;

	UPROPERTY()
	float Poise = 100.f;

	UPROPERTY()
	bool bIsBlocking = false;

	UPROPERTY()
	bool bShouldInterrupt = true;

	UPROPERTY()
	bool bIsInvincible = false;

	


public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxPoise = 100.0f;

	

	UFUNCTION(BlueprintPure)
	FORCEINLINE float GetHealth() const { return Health/MaxHealth; }

	UFUNCTION(BlueprintPure)
	FORCEINLINE float GetPoise() const { return Poise / MaxPoise; }

	UFUNCTION(BlueprintPure)
	FORCEINLINE bool IsDead() const { return bIsDead; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetShouldInterrupt(bool bCanInterrupt) { bShouldInterrupt = bCanInterrupt; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetShouldInvincible(bool bShouldInvincible) { bIsInvincible = bShouldInvincible; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetBlocking(bool bShouldBlocking) { bIsBlocking = bShouldBlocking; }

	

	UFUNCTION(BlueprintCallable)
	bool TakeDamage(AActor* DamageCauser, const struct FDamageInfo& DamageInfo, FVector ImpactPoint);

	UFUNCTION(BlueprintCallable)
	float DecreaseHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	float IncreaseHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	float DecreasePoise(float Amount);

	UFUNCTION(BlueprintCallable)
	float IncreasePoise(float Amount);





};
