// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "EncounterForge/Player/Data/PlayerDataTypes.h"
#include "PlayerAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API UPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
    virtual void NativeInitializeAnimation() override;
    virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
    UPROPERTY(BlueprintReadOnly, Category = "References")
    TObjectPtr<class AEncounterPlayerBase> PlayerChr;

    UPROPERTY(BlueprintReadOnly, Category = "References")
    TObjectPtr<class UCharacterMovementComponent> MovementCpo;

    UPROPERTY(BlueprintReadOnly, Category = "References")
    EPlayerActionStates ActionState = EPlayerActionStates::EPAS_Unoccupied;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float GroundSpeed;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    float Direction;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    bool bIsAccelarating;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    bool bIsFalling;

    UPROPERTY(BlueprintReadOnly, Category = "Movement")
    FVector Velocity;

    UPROPERTY(BlueprintReadOnly, Category = "Rotation")
    float AimRoll;

    UPROPERTY(BlueprintReadOnly, Category = "Rotation")
    float AimYaw;

    UPROPERTY(BlueprintReadOnly, Category = "Rotation")
    float AimPitch;
	
};
