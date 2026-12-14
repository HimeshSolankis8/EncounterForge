#pragma once

#include "CoreMinimal.h"
#include "EnemyDataTypes.generated.h"

UENUM(BlueprintType)
enum class EEnemyAiState : uint8 
{
	EEAS_Passive    UMETA(DisplayName = "Passive"),
	EEAS_Attacking    UMETA(DisplayName = "Attacking"),
	EEAS_Seeking    UMETA(DisplayName = "Seeking"),

	EEAS_MAX UMETA(Hidden)
};