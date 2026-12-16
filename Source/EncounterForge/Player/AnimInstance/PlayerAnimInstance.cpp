// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/AnimInstance/PlayerAnimInstance.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "Kismet/KismetMathLibrary.h"
#include "KismetAnimationLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"

void UPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	PlayerChr = Cast<AEncounterPlayerBase>(TryGetPawnOwner());
	if (PlayerChr)
	{
		MovementCpo = PlayerChr->GetCharacterMovement();
	}

}

void UPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// if Player isnt valid, dont do anything at all
	if (PlayerChr == nullptr) return;


	// What is the Speed of Player
	Velocity = PlayerChr->GetVelocity();
	GroundSpeed = Velocity.Size2D();

	// Calc Direction of where the movement of Player heading towards
	Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, PlayerChr->GetActorRotation());


	// if MovementComponent isnt Valid, Dont Set Variables that are Depends on it
	if (MovementCpo)
	{
		bIsAccelarating = GroundSpeed > 3.f && !MovementCpo->GetCurrentAcceleration().IsNearlyZero();

		bIsFalling = MovementCpo->IsFalling();
	}


	// Aim Pitch, Roll, & Yaw for AimOffset
	FRotator DeltaRotation = UKismetMathLibrary::NormalizedDeltaRotator(PlayerChr->GetBaseAimRotation(), PlayerChr->GetActorRotation());
	AimPitch = DeltaRotation.Pitch;
	AimRoll = DeltaRotation.Roll;
	AimYaw = DeltaRotation.Yaw;


	// Set PlayerActionState
	ActionState = PlayerChr->GetCurrentActionState();

}
