// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "Engine/Engine.h"

// Engine Components
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

// New Components
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "EncounterForge/Combat/CombatComponent.h"
#include "EncounterForge/Player/Combat/PlayerActionComponent.h"
#include "EncounterForge/Combat/Components/BlockComponent.h"
#include "EncounterForge/Combat/Components/DodgeComponent.h"

// Libraries
#include "Kismet/KismetMathLibrary.h"

// Data
#include "EncounterForge/Combat/Damageable/DamageInfo.h"


// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================

AEncounterPlayerBase::AEncounterPlayerBase() 
{
    MyTeam = ETeamType::ETT_B;

    // Components Creation
    ActionComponent = CreateDefaultSubobject<UPlayerActionComponent>(TEXT("ActionComponent"));
    DodgeComponent = CreateDefaultSubobject<UDodgeComponent>(TEXT("DodgeComponent"));
    BlockComponent = CreateDefaultSubobject<UBlockComponent>(TEXT("BlockComponent"));

    // Components Setup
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

    if (ActionComponent)
    {
        // Delegates
        ActionComponent->OnActionStateChanged.AddDynamic(this, &AEncounterPlayerBase::OnActionStateChanged);
    }
    
    if (BlockComponent)
    {
        BlockComponent->BlockingEnd.AddDynamic(this, &AEncounterPlayerBase::HandleOnBlockEnd);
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
        Input->BindAction(AbilityInputDASH, ETriggerEvent::Started, this, &AEncounterPlayerBase::DASH);
        Input->BindAction(AbilityInputGVORTEX, ETriggerEvent::Started, this, &AEncounterPlayerBase::GVORTEX);
        Input->BindAction(AbilityInputTWINSOUL, ETriggerEvent::Started, this, &AEncounterPlayerBase::TWINSOUL);
    }


}

void AEncounterPlayerBase::MoveForward(const FInputActionValue& Value)
{
    const float Scale = Value.Get<float>();

    const FRotator YawRot(0.f, GetControlRotation().Yaw, 0.f); // Pitch, Yaw, Roll
    const FVector Direction = UKismetMathLibrary::GetForwardVector(YawRot);

    AddMovementInput(Direction, Scale);
}

void AEncounterPlayerBase::MoveRight(const FInputActionValue& Value)
{
    const float Scale = Value.Get<float>();

    const FRotator YawRot(0.f, GetControlRotation().Yaw, GetControlRotation().Roll); // Pitch, Yaw, Roll
    const FVector Direction = UKismetMathLibrary::GetRightVector(YawRot);

    AddMovementInput(Direction, Scale);
}

void AEncounterPlayerBase::JumpSprint(const FInputActionValue& Value)
{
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
    if (!ActionComponent || !CombatComponent) return;

    FDamageInfo thisDamageInfo;
    thisDamageInfo.DamageAmount = 20.f;
    thisDamageInfo.DamageType = EDamageType::EDT_Melee;
    thisDamageInfo.bShouldknockback = false;
    thisDamageInfo.bCanBeBlocked = true;
    thisDamageInfo.bCanBeParried = true;

    CombatComponent->InitializeAttackObject(thisDamageInfo);

    if (GetCurrentActionState() == EPlayerActionStates::EPAS_Unoccupied)
    {
        CurActionState = EPlayerActionStates::EPAS_Attack;

        if (GetCharacterMovement()->IsFalling())
        {
            ActionComponent->HandleJumpAttack();
            return;
        }

        ActionComponent->HandlePrimaryAttackStart();
        return;
    }
    else if (GetCurrentActionState() == EPlayerActionStates::EPAS_Attack)
    {
        ActionComponent->HandlePrimaryAttackCombo();
    }
    return;
}

void AEncounterPlayerBase::Dodge(const FInputActionValue& Value)
{
    if (!DodgeComponent || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    CurActionState = EPlayerActionStates::EPAS_Dodge;
    DodgeComponent->ExecuteDodge();
}

void AEncounterPlayerBase::Healing(const FInputActionValue& Value)
{
    if (!ActionComponent || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    CurActionState = EPlayerActionStates::EPAS_Healing;

    ActionComponent->HandleHealing();

}

void AEncounterPlayerBase::BlockStart(const FInputActionValue& Value)
{
    if (!BlockComponent || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;
    
    GetDamageable()->SetBlocking(true);
    BlockComponent->HandleBlockStart();
}

void AEncounterPlayerBase::BlockEnd(const FInputActionValue& Value)
{
    if (!BlockComponent) return;
    BlockComponent->HandleBlockEnd();
}

void AEncounterPlayerBase::DASH(const FInputActionValue& Value)
{
    if (CurActionState != EPlayerActionStates::EPAS_Unoccupied || !ActionComponent) return;
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            30.f,
            FColor::Red,
            FString(TEXT("Input is Working"))
            );
    }
    CurActionState = EPlayerActionStates::EPAS_Ability;
    ActionComponent->AbilityInput(EPlayerAbilities::EPA_Dash);
    
}

void AEncounterPlayerBase::TWINSOUL(const FInputActionValue& Value)
{
    if (CurActionState != EPlayerActionStates::EPAS_Unoccupied || !ActionComponent) return;
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            30.f,
            FColor::Red,
            FString(TEXT("Input is Working"))
            );
    }
    CurActionState = EPlayerActionStates::EPAS_Ability;
    ActionComponent->AbilityInput(EPlayerAbilities::EPA_TwinSoul);
}

void AEncounterPlayerBase::GVORTEX(const FInputActionValue& Value)
{
    if (CurActionState != EPlayerActionStates::EPAS_Unoccupied || !ActionComponent) return;
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            30.f,
            FColor::Red,
            FString(TEXT("Input is Working"))
            );
    }
    CurActionState = EPlayerActionStates::EPAS_Ability;
    ActionComponent->AbilityInput(EPlayerAbilities::EPA_GVortex);
}


// =============================================================================================================
// ----------------- Handles -----------------
// =============================================================================================================

void AEncounterPlayerBase::HandleOnBlockEnd()
{
    CurActionState = EPlayerActionStates::EPAS_Unoccupied;
    GetDamageable()->SetBlocking(false);
}

void AEncounterPlayerBase::HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint)
{
    Super::HandleOnHitReceived(bShouldKnockback, ImpactPoint);

    if (!HitReactMontage || !ActionComponent) return;

    float Angle = CombatComponent->GetHitDirection(ImpactPoint);
    FName SectionName = CombatComponent->GetHitDirectionNameByAngle(Angle);

    if (GetMesh()->GetAnimInstance())
    {
        PlayAnimMontage(HitReactMontage);
        GetMesh()->GetAnimInstance()->Montage_JumpToSection(SectionName, HitReactMontage);
    }
}

void AEncounterPlayerBase::HandleOnDead()
{
    Super::HandleOnDead();

    if (!DeathMontage || !ActionComponent || !GetMesh()->GetAnimInstance()) return;

    if (!DeathMontage) return;
    PlayAnimMontage(DeathMontage);

    FOnMontageEnded DeathEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
        [this](UAnimMontage* Montage, bool Interrupted)
        {
            Destroy();
        });

    GetMesh()->GetAnimInstance()->Montage_SetEndDelegate(DeathEndDelegate, DeathMontage);
}



// =============================================================================================================
// ----------------- Getter and Setters -----------------
// =============================================================================================================

void AEncounterPlayerBase::OnActionStateChanged(EPlayerActionStates NewState)
{
    CurActionState = NewState;
}



