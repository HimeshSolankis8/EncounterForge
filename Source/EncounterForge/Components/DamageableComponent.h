// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EncounterForge/DataStructures/DamageInfo.h"
#include "DamageableComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class ENCOUNTERFORGE_API UDamageableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDamageableComponent();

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
	bool bShouldInterrupt = false;

	UPROPERTY()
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



	UFUNCTION(BlueprintCallable)
	bool TakeDamage(const struct FDamageInfo& DamageInfo);




};
