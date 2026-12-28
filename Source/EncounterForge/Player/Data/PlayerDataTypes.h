#pragma once

#include "CoreMinimal.h"
#include "PlayerDataTypes.generated.h"

UENUM(BlueprintType)
enum class EPlayerActionStates : uint8
{
    EPAS_Unoccupied    UMETA(DisplayName = "Unoccupied"),
    EPAS_Attack        UMETA(DisplayName = "Attack"),
    EPAS_Ability       UMETA(DisplayName = "Ability"),
    EPAS_Healing       UMETA(DisplayName = "Healing"),
    EPAS_Dodge         UMETA(DisplayName = "Dodge"),
    EPAS_Blocking      UMETA(DisplayName = "Blocking"),

    EPAS_MAX UMETA(Hidden)
};

UENUM(BlueprintType)
enum class EPlayerAbilities : uint8
{
    EPA_None   UMETA(DisplayName = "None"),
    EPA_Dash       UMETA(DisplayName = "Dash"),
    EPA_TwinSoul    UMETA(DisplayName = "TwinSoul"),
    EPA_GVortex UMETA(DisplayName = "GVortex"),
    
    EPA_MAX UMETA(Hidden)
};

