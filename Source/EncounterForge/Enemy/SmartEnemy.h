// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SmartEnemy.generated.h"

USTRUCT(BlueprintType)
struct FEnemyIdealRange 
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float DefendRadius = 400.f;

	UPROPERTY(EditAnywhere)
	float AttackRadius = 200.f;
};

UENUM(BlueprintType)
enum class EMovementSpeed : uint8
{
	EMS_Idle    UMETA(DisplayName = "Idle"),
	EMS_Normal    UMETA(DisplayName = "Normal"),
	EMS_Sprint    UMETA(DisplayName = "Sprint"),

	EMS_MAX    UMETA(Hidden)
};


// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class USmartEnemy : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ENCOUNTERFORGE_API ISmartEnemy
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:


	UFUNCTION()
	virtual float SetMovementSpeed(EMovementSpeed MovementSpeed) = 0;

	UFUNCTION()
	virtual FEnemyIdealRange GetEnemyIdealRange() = 0;

	UFUNCTION()
	virtual class UBehaviorTree* GetBehaviorTree() = 0;





};
