// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterCharacterBase.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

UCLASS()
class ENCOUNTERFORGE_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCombatComponent();
	
	virtual void BeginPlay() override;
	
private:
	AEncounterCharacterBase* OwningCharacter;

public: // Helper
	
	UFUNCTION(BlueprintCallable, Category = "Helper")
	float GetHitDirection(const FVector& ImpactPoint) const;

	UFUNCTION(BlueprintCallable, Category = "Helper")
	FName GetHitDirectionNameByAngle(float Angle);

	UFUNCTION(BlueprintCallable, Category = "Helper")
	FVector GetGroundLocation(FVector OwnerLocation, TArray<AActor*> IgnoredActors);
	
	
};
