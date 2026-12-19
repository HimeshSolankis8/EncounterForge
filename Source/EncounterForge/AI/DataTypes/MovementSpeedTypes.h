#pragma once

#include "CoreMinimal.h"
#include "MovementSpeedTypes.generated.h"

UENUM(BlueprintType)
enum class EMovementSpeed : uint8
{
	EMS_Idle    UMETA(DisplayName = "Idle"),
	EMS_Normal    UMETA(DisplayName = "Normal"),
	EMS_Sprint    UMETA(DisplayName = "Sprint"),

	EMS_MAX    UMETA(Hidden)
};