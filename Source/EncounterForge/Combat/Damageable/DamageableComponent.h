// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageInfo.h"
#include "DamageableComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, Percentage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHitReceived, FVector, ImpactPoint);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBlocking, bool, bCanBeParried, AActor*, DamageCauser);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDead);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBlockCracked);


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
	FOnBlockCracked OnBlockCracked;

	UPROPERTY(BlueprintAssignable, Category = "Damageable")
	FOnDead OnDead;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;


public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
	

private:

	UPROPERTY()
	float Health = 100.0f;

	UPROPERTY()
	bool bIsDead = false;

	UPROPERTY()
	float BlockArmor = 100.f;

	UPROPERTY()
	bool bIsBlocking = false;

	UPROPERTY()
	bool bShouldInterrupt = false;

	UPROPERTY()
	bool bIsInvincible = false;

	


public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxBlockArmor = 100.0f;

	

	UFUNCTION(BlueprintPure)
	FORCEINLINE float GetHealth() const { return Health/MaxHealth; }

	UFUNCTION(BlueprintPure)
	FORCEINLINE float GetBlockArmor() const { return BlockArmor / MaxBlockArmor; }

	UFUNCTION(BlueprintPure)
	FORCEINLINE bool IsDead() const { return bIsDead; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetShouldInterrupt(bool bCanInterrupt) { bShouldInterrupt = bCanInterrupt; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetShouldInvincible(bool bShouldInvincible) { bIsInvincible = bShouldInvincible; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetBlocking(bool bShouldBlocking) { bIsBlocking = bShouldBlocking; }

	

	UFUNCTION(BlueprintCallable)
	bool TakeDamage(const struct FDamageInfo& DamageInfo);

	UFUNCTION(BlueprintCallable)
	float DecreaseHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	float IncreaseHealth(float Amount);

	UFUNCTION(BlueprintCallable)
	float DecreaseBlockArmor(float Amount);

	UFUNCTION(BlueprintCallable)
	float IncreaseBlockArmor(float Amount);





};
