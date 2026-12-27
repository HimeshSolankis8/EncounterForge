#pragma once

#include "CoreMinimal.h"
#include "DamageTypes.generated.h"

UENUM(BlueprintType)
enum class EDamageType : uint8
{
    EDT_None          UMETA(DisplayName = "None"),
    EDT_Melee         UMETA(DisplayName = "Melee"),
    EDT_Projectile    UMETA(DisplayName = "Projectile"),
    EDT_Explosive     UMETA(DisplayName = "Explosive"),
    EDT_Environment   UMETA(DisplayName = "Environment"),

    EDT_MAX UMETA(Hidden)
};