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
#include "EncounterForge/Player/Combat/PComboComponent.h"
#include "EncounterForge/Combat/Defense/BlockComponent.h"
#include "EncounterForge/Combat/Dodge/DodgeComponent.h"

// Libraries
#include "Kismet/KismetMathLibrary.h"

// Data
#include "Combat/PAbilitiesComponent.h"
#include "EncounterForge/Combat/Damageable/DamageInfo.h"
#include "EncounterForge/Combat/HitDetection/HitDetectionComponent.h"


// =============================================================================================================
// -----------------Defaults/BeginPlay/Tick-----------------
// =============================================================================================================

AEncounterPlayerBase::AEncounterPlayerBase() 
{
    MyTeam = ETeamType::ETT_B;

    // Components Creation
    CloneSpawnPT = CreateDefaultSubobject<USceneComponent>(TEXT("CloneSpawnPt"));
    CloneSpawnPT->SetupAttachment(GetRootComponent());
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(GetRootComponent());
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    
    ComboComponent = CreateDefaultSubobject<UPComboComponent>(TEXT("ComboComponent"));
    AbilityComponent = CreateDefaultSubobject<UPAbilitiesComponent>(TEXT("AbilityComponent"));
    DodgeComponent = CreateDefaultSubobject<UDodgeComponent>(TEXT("DodgeComponent"));
    BlockComponent = CreateDefaultSubobject<UBlockComponent>(TEXT("BlockComponent"));

    // Camera Settings
    CameraBoom->TargetArmLength = 400.f;
    CameraBoom->SocketOffset = FVector(0.f, 50.f, 90.f);

}

void AEncounterPlayerBase::BeginPlay()
{
    Super::BeginPlay();

    if (ComboComponent)
    {
        ComboComponent->ComboEnd.AddDynamic(this, &AEncounterPlayerBase::OnComboComplete);
    }
    
    if (AbilityComponent)
    {
        AbilityComponent->AbilityEnd.AddDynamic(this, &AEncounterPlayerBase::HandleAbilityEnd);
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
    if (!ComboComponent) return;
    
    if (GetCurrentActionState() == EPlayerActionStates::EPAS_Unoccupied)
    {
        CurActionState = EPlayerActionStates::EPAS_Attack;
        HitDetectionComponent->InitHitDetection();

        if (GetCharacterMovement()->IsFalling())
        {
            ComboComponent->OnJumpAttack();
            return;
        }

        ComboComponent->HandleComboStart();
        return;
    }
    if (GetCurrentActionState() == EPlayerActionStates::EPAS_Attack)
    {
        ComboComponent->HandleComboSave();
    }
}

void AEncounterPlayerBase::Dodge(const FInputActionValue& Value)
{
    if (!DodgeComponent || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    CurActionState = EPlayerActionStates::EPAS_Dodge;
    DodgeComponent->ExecuteDodge();
}

void AEncounterPlayerBase::Healing(const FInputActionValue& Value)
{
    if (!ComboComponent || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;

    CurActionState = EPlayerActionStates::EPAS_Healing;

    ComboComponent->HandleHealing();

}

void AEncounterPlayerBase::BlockStart(const FInputActionValue& Value)
{
    if (!BlockComponent || GetCurrentActionState() != EPlayerActionStates::EPAS_Unoccupied) return;
    
    BlockComponent->SetBlocking(true);
    BlockComponent->HandleBlockStart();
}

void AEncounterPlayerBase::BlockEnd(const FInputActionValue& Value)
{
    if (!BlockComponent) return;
    BlockComponent->HandleBlockEnd();
}

void AEncounterPlayerBase::DASH(const FInputActionValue& Value)
{
    if (CurActionState != EPlayerActionStates::EPAS_Unoccupied || !AbilityComponent) return;
    
    if (AbilityComponent->AbilityInput(EPlayerAbilities::EPA_Dash))
    {
        CurActionState = EPlayerActionStates::EPAS_Ability;
    }
}

void AEncounterPlayerBase::TWINSOUL(const FInputActionValue& Value)
{
    if (CurActionState != EPlayerActionStates::EPAS_Unoccupied || !AbilityComponent) return;
    
    if (AbilityComponent->AbilityInput(EPlayerAbilities::EPA_TwinSoul))
    {
        CurActionState = EPlayerActionStates::EPAS_Ability;
    }
}

void AEncounterPlayerBase::GVORTEX(const FInputActionValue& Value)
{
    if (CurActionState != EPlayerActionStates::EPAS_Unoccupied || !AbilityComponent) return;
   
    if (AbilityComponent->AbilityInput(EPlayerAbilities::EPA_GVortex))
    {
        CurActionState = EPlayerActionStates::EPAS_Ability;
    }
}


// =============================================================================================================
// ----------------- Handles -----------------
// =============================================================================================================

void AEncounterPlayerBase::HandleAbilityEnd()
{
    CurActionState = EPlayerActionStates::EPAS_Unoccupied;
}

void AEncounterPlayerBase::HandleOnBlockEnd()
{
    CurActionState = EPlayerActionStates::EPAS_Unoccupied;
    BlockComponent->SetBlocking(false);
}

void AEncounterPlayerBase::OnComboComplete()
{
    CurActionState = EPlayerActionStates::EPAS_Unoccupied;
}

void AEncounterPlayerBase::HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint)
{
    Super::HandleOnHitReceived(bShouldKnockback, ImpactPoint);

    if (!HitReactMontage || !ComboComponent) return;
    
    FName SectionName = DamageableComponent->
        GetHitDirectionNameByAngle(DamageableComponent->GetHitDirection(ImpactPoint));

    if (GetMesh()->GetAnimInstance())
    {
        PlayAnimMontage(HitReactMontage);
        GetMesh()->GetAnimInstance()->Montage_JumpToSection(SectionName, HitReactMontage);
    }
}

void AEncounterPlayerBase::HandleOnDead()
{
    Super::HandleOnDead();

    if (!DeathMontage || !ComboComponent || !GetMesh()->GetAnimInstance()) return;

    if (!DeathMontage) return;
    PlayAnimMontage(DeathMontage);

    FOnMontageEnded DeathEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
        [this](UAnimMontage* Montage, bool Interrupted)
        {
            Destroy();
        });

    GetMesh()->GetAnimInstance()->Montage_SetEndDelegate(DeathEndDelegate, DeathMontage);
}

void AEncounterPlayerBase::Handle_HitDetectedActor(const FHitResult& HitResult)
{
    if (IDamageable* IDamage = Cast<IDamageable>(HitResult.GetActor()))
    {
        FDamageInfo DamageInfo;
        DamageInfo.DamageAmount = 20.f;
        DamageInfo.bCanBeBlocked = true;
        DamageInfo.bCanBeParried = true;
        DamageInfo.DamageType = EDamageType::EDT_Melee;
        
        IDamage->TakeDamage(this, DamageInfo, HitResult.ImpactPoint);
    }
}

bool AEncounterPlayerBase::TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint)
{
    if (!DamageableComponent) return false;
    
    if (BlockComponent)
    {
        if (BlockComponent->CanBlockAttack(DamageInfo.bCanBeBlocked))
        {
            BlockComponent->HandleBlockedAttack(DamageInfo.bCanBeParried, DamageCauser, DamageInfo.DamageAmount);
            return false;
        }
    }
    
    return DamageableComponent->TakeDamage(DamageCauser, DamageInfo, ImpactPoint);
}


// =============================================================================================================
// ----------------- Getter and Setters -----------------
// =============================================================================================================


