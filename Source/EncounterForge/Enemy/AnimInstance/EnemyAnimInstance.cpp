// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/AnimInstance/EnemyAnimInstance.h"
#include "EncounterForge/Enemy/EncounterEnemyBase.h"
#include "Kismet/KismetMathLibrary.h"
#include "KismetAnimationLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"

void UEnemyAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	EnemyChr = Cast<AEncounterEnemyBase>(TryGetPawnOwner());
	if (EnemyChr)
	{
		MovementCpo = EnemyChr->GetCharacterMovement();
	}
}

void UEnemyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	// if Enemy isnt valid, dont do anything at all
	if (EnemyChr == nullptr) return;


	// What is the Speed of Enemy
	Velocity = EnemyChr->GetVelocity();
	GroundSpeed = Velocity.Size2D();

	// Calc Direction of where the movement of Enemy heading towards
	Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, EnemyChr->GetActorRotation());


	// if MovementComponent isnt Valid, Dont Set Variables that are Depends on it
	if (MovementCpo)
	{
		bIsAccelarating = GroundSpeed > 3.f && !MovementCpo->GetCurrentAcceleration().IsNearlyZero();

		bIsFalling = MovementCpo->IsFalling();
	}

	//Check if Enemy is Dead ?
	bIsEnemyDead = EnemyChr->GetIsEnemyDead();
}
