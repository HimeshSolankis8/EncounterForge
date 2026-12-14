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


UENUM(BlueprintType)
enum class EDamageResponses : uint8
{
    EDR_None          UMETA(DisplayName = "None"),
    EDR_HitReact      UMETA(DisplayName = "HitReact"),
    EDR_Stagger       UMETA(DisplayName = "Stagger"),
    EDR_Knockback     UMETA(DisplayName = "Knockback"),
    EDR_Stunned       UMETA(DisplayName = "Stunned"),

    EDR_MAX UMETA(Hidden)
};