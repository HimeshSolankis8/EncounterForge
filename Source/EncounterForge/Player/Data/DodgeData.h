#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "DodgeData.generated.h"


USTRUCT(BlueprintType)
struct FDodgeData : public FTableRowBase
{
	GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FName DirectionName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float GreaterThan = 0.f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float LessThan = 0.f;
};