// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "EncounterForge/Player/Combat/PlayerCombatComponent.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EncounterForge/Combat/Damageable/DamageInfo.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"






// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================

AEncounterPlayerBase::AEncounterPlayerBase() 
{

    MyTeam = ETeamType::ETT_B;


    CombatComponent = CreateDefaultSubobject<UPlayerCombatComponent>(TEXT("CombatComponent"));

    // Components
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetRootComponent());
    CameraBoom->TargetArmLength = 400.f;
    CameraBoom->SocketOffset = FVector(0.f, 50.f, 90.f);

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);

}

void AEncounterPlayerBase::BeginPlay()
{
    Super::BeginPlay();

    if (GetPlayerCombatCompo())
    {
        // SetValues
        GetPlayerCombatCompo()->DodgeTable = PlayerDefination->DodgeTable;
        
        // Delegates
        GetPlayerCombatCompo()->OnActionStateChanged.AddDynamic(this, &AEncounterPlayerBase::OnActionStateChanged);
        GetPlayerCombatCompo()->OnBlockingEnd.AddDynamic(this, &AEncounterPlayerBase::HandleOnBlockEnd);
    }

}

// =============================================================================================================
// ----------------- Inputs & Handles -----------------
// =============================================================================================================

void AEncounterPlayerBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        Input->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &AEncounterPlayerBase::MoveForward);
        Input->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &AEncounterPlayerBase::MoveRight);
        Input->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AEncounterPlayerBase::MouseLook);
        Input->BindAction(JumpSprintAction, ETriggerEvent::Started, this, &AEncounterPlayerBase::JumpSprint);
        Input->BindAction(DodgeAction, ETriggerEvent::Started, this, &AEncounterPlayerBase::Dodge);
        Input->BindAction(PrimaryAttackAction, ETriggerEvent::Started, this, &AEncounterPlayerBase::PrimaryAttackStart);
        Input->BindAction(HealingAction, ETriggerEvent::Started, this, &AEncounterPlayerBase::Healing);
        Input->BindAction(BlockParryAction, ETriggerEvent::Started, this, &AEncounterPlayerBase::BlockStart);
        Input->BindAction(BlockParryAction, ETriggerEvent::Canceled, this, &AEncounterPlayerBase::BlockEnd);
        Input->BindAction(BlockParryAction, ETriggerEvent::Completed, this, &AEncounterPlayerBase::BlockEnd);
    }


}

void AEncounterPlayerBase::MoveForward(const FInputActionValue& Value)
{

    if (!GetPlayerCombatCompo()) return;

    const float Scale = Value.Get<float>();

    const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f); // Pitch, Yaw, Roll
    const FVector Direction = UKismetMathLibrary::GetForwardVector(YawRot);

    AddMovementInput(Direction, Scale);
}

void AEncounterPlayerBase::MoveRight(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo()) return;

    const float Scale = Value.Get<float>();

    const FRotator YawRot(0.f, GetControlRotation().Yaw, GetControlRotation().Roll); // Pitch, Yaw, Roll
    const FVector Direction = UKismetMathLibrary::GetRightVector(YawRot);

    AddMovementInput(Direction, Scale);
}

void AEncounterPlayerBase::JumpSprint(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo()) return;

    Jump();
}

void AEncounterPlayerBase::MouseLook(const FInputActionValue& Value)
{
    const FVector2D Axis = Value.Get<FVector2D>();
    AddControllerYawInput(Axis.X);
    AddControllerPitchInput(Axis.Y);
}

void AEncounterPlayerBase::PrimaryAttackStart(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo()) return;

    FDamageInfo thisDamageInfo;
    thisDamageInfo.DamageAmount = 20.f;
    thisDamageInfo.DamageCauser = this;
    thisDamageInfo.DamageType = EDamageType::EDT_Melee;
    thisDamageInfo.DamageResponse = EDamageResponses::EDR_HitReact;
    thisDamageInfo.bCanBeBlocked = true;
    thisDamageInfo.bCanBeParried = true;

    CombatComponent->InitializeAttackObject(thisDamageInfo);

    if (GetCurrentActionState() == EPlayerActionStates::EPAS_Unoccupied)
    {
        CurActionState = EPlayerActionStates::EPAS_Attack;

        if (GetCharacterMovement()->IsFalling())
        {
            GetPlayerCombatCompo()->HandleJumpAttack(PlayerDefination->AirSlashMontage);
            return;
        }

        GetPlayerCombatCompo()->HandlePrimaryAttackStart(PlayerDefination->PrimaryComboMontage);
        return;
    }

    else if (GetCurrentActionState() == EPlayerActionStates::EPAS_Attack)
    {
        GetPlayerCombatCompo()->HandlePrimaryAttackCombo();
    }

    return;

}

void AEncounterPlayerBase::Dodge(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo() || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    CurActionState = EPlayerActionStates::EPAS_Dodge;
    GetPlayerCombatCompo()->HandleDodgeInput(PlayerDefination->DodgeMontage);
}

void AEncounterPlayerBase::Healing(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo() || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    CurActionState = EPlayerActionStates::EPAS_Healing;

    GetPlayerCombatCompo()->HandleHealing(PlayerDefination->HealingMontage);

}

void AEncounterPlayerBase::BlockStart(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo() || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    GetDamageable()->SetBlocking(true);

    GetPlayerCombatCompo()->HandleBlockStart(PlayerDefination->BlockStartMontage);

}

void AEncounterPlayerBase::BlockEnd(const FInputActionValue& Value)
{
    if (!GetPlayerCombatCompo()) return;

    GetPlayerCombatCompo()->HandleBlockEnd(PlayerDefination->BlockEndMontage);

}



// =============================================================================================================
// ----------------- Handles -----------------
// =============================================================================================================

void AEncounterPlayerBase::HandleOnBlockEnd()
{
    CurActionState = EPlayerActionStates::EPAS_Unoccupied;
    GetDamageable()->SetBlocking(false);
}

void AEncounterPlayerBase::HandleOnHitReceived(FVector ImpactPoint)
{
    Super::HandleOnHitReceived(ImpactPoint);

    if (!PlayerDefination->HitReactMontage || !CombatComponent) return;

    float Angle = CombatComponent->GetHitDirection(ImpactPoint);
    FName SectionName = CombatComponent->GetHitDirectionNameByAngle(Angle);

    if (GetMesh()->GetAnimInstance())
    {
        PlayAnimMontage(PlayerDefination->HitReactMontage);
        GetMesh()->GetAnimInstance()->Montage_JumpToSection(SectionName, PlayerDefination->HitReactMontage);
    }
}

void AEncounterPlayerBase::HandleOnDead()
{
    Super::HandleOnDead();

    if (!PlayerDefination->DeathMontage || !CombatComponent || !GetMesh()->GetAnimInstance()) return;

    UAnimMontage* Death = PlayerDefination->DeathMontage;

    if (!Death) return;
    PlayAnimMontage(Death);

    FOnMontageEnded DeathEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
        [this](UAnimMontage* Montage, bool Interrupted)
        {
            Destroy();
        });

    GetMesh()->GetAnimInstance()->Montage_SetEndDelegate(DeathEndDelegate, Death);
}



// =============================================================================================================
// ----------------- Getter and Setters -----------------
// =============================================================================================================

void AEncounterPlayerBase::OnActionStateChanged(EPlayerActionStates NewState)
{
    CurActionState = NewState;
}

UPlayerCombatComponent* AEncounterPlayerBase::GetPlayerCombatCompo() const
{
    return Cast<UPlayerCombatComponent>(CombatComponent);
}



