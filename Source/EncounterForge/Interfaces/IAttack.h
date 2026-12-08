// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IAttack.generated.h"


USTRUCT(BlueprintType)
struct FTracingLocation2V
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tracing")
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tracing")
	FVector EndLocation = FVector::ZeroVector;
};

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UIAttack : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class ENCOUNTERFORGE_API IIAttack
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Attack")
	FTracingLocation2V GetPrimaryTracingLocation();

	virtual FTracingLocation2V GetPrimaryTracingLocation_Implementation();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Attack")
	FTracingLocation2V GetSecondaryTracingLocation();

	virtual FTracingLocation2V GetSecondaryTracingLocation_Implementation();



};
