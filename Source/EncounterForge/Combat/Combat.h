// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Combat.generated.h"


USTRUCT(BlueprintType)
struct FTracingLocation2V
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tracing")
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tracing")
	FVector EndLocation = FVector::ZeroVector;
};

UENUM(BlueprintType)
enum class ETeamType : uint8
{
	ETT_A    UMETA(DisplayName = "Team A"),
	ETT_B    UMETA(DisplayName = "Team B"),
	ETT_C    UMETA(DisplayName = "Team C"),

	ETT_MAX    UMETA(Hidden)
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UCombat : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ENCOUNTERFORGE_API ICombat
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	FTracingLocation2V GetPrimaryTracingLocation();

	virtual FTracingLocation2V GetPrimaryTracingLocation_Implementation();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	FTracingLocation2V GetSecondaryTracingLocation();

	virtual FTracingLocation2V GetSecondaryTracingLocation_Implementation();



	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	ETeamType GetTeam();

	virtual ETeamType GetTeam_Implementation();


	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Combat")
	void OnDeathEnd();

	virtual void OnDeathEnd_Implementation();



};
