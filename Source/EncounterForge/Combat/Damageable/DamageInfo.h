#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageTypes.h"
#include "DamageInfo.generated.h"


USTRUCT(BlueprintType)
struct FDamageInfo
{
    GENERATED_BODY()


    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DamageAmount = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EDamageType DamageType = EDamageType::EDT_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bShouldknockback = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldForceInterrupt = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bCanBeBlocked = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    bool bCanBeParried = false;
    
};