#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageInfo.generated.h"


USTRUCT(BlueprintType)
struct FDamageInfo
{
    GENERATED_BODY()



    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TObjectPtr<AActor> DamageCauser = nullptr;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float DamageAmount{0.0f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool CanInterrupt{ false };

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector ImpactPoint{ FVector::ZeroVector };
    
};