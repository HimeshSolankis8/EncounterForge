// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "EncounterForge/Player/Combat/PlayerCombatComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"

AEncounterPlayerBase::AEncounterPlayerBase() 
{
    // Components
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetRootComponent());
    CameraBoom->TargetArmLength = 300.f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);

}

void AEncounterPlayerBase::BeginPlay()
{
    Super::BeginPlay();
}

UPlayerCombatComponent* AEncounterPlayerBase::GetPlayerCombatCompo() const 
{
    return Cast<UPlayerCombatComponent>(CombatComponent);
}