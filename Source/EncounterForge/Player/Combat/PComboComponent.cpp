// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/Combat/PComboComponent.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "Animation/AnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "EncounterForge/Combat/CombatComponent.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"


UPComboComponent::UPComboComponent()
{
}

void UPComboComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwner())
	{
		OwningPlayer = Cast<AEncounterPlayerBase>(GetOwner());
		
		if (OwningPlayer)
		{
			PlayerAnimInstance = OwningPlayer->GetMesh()->GetAnimInstance();
			CombatComponent = OwningPlayer->GetCombat();
			
			if (PlayerAnimInstance)
			{
				PlayerAnimInstance->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &UPComboComponent::OnNotifyBegin);
				PlayerAnimInstance->OnPlayMontageNotifyEnd.AddUniqueDynamic(this, &UPComboComponent::OnNotifyEnd);
			}
		}
	}
}


// =============================================================================================================
// ----------------- Input Handlers -----------------
// =============================================================================================================

void UPComboComponent::HandleHealing()
{
	if (!OwningPlayer || !HealingMontage) return;

	if (PlayerAnimInstance)
	{
		OwningPlayer->PlayAnimMontage(HealingMontage);
	}

}

void UPComboComponent::HandlePrimaryAttackStart()
{
	if (!OwningPlayer || PrimaryComboMontages.IsEmpty()) return;

	if (PlayerAnimInstance)
	{
		UAnimMontage* CurAttack = PrimaryComboMontages[FMath::RandRange(0, PrimaryComboMontages.Num() - 1)];
		
		OwningPlayer->PlayAnimMontage(CurAttack);

		FOnMontageEnded PrimaryAttackEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
			[this](UAnimMontage* NewMontage, bool bInterrupted)
			{
				HandlePrimaryAttackEnd();
			});

		// Must be called AFTER Montage_Play
		PlayerAnimInstance->Montage_SetEndDelegate(PrimaryAttackEndDelegate, CurAttack);
	}
}

void UPComboComponent::HandleJumpAttack()
{
	if (!OwningPlayer || !AirSwingMontage || !PlayerAnimInstance) return;

	OwningPlayer->PlayAnimMontage(AirSwingMontage);

	FOnMontageEnded JumpAttackEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
		[this](UAnimMontage* NewMontage, bool bInterrupted)
		{
			OnAttackEnd();
		});

	// Must be called AFTER Montage_Play
	PlayerAnimInstance->Montage_SetEndDelegate(JumpAttackEndDelegate, AirSwingMontage);
}

void UPComboComponent::HandlePrimaryAttackCombo()
{
	OnComboWindow.Broadcast();
}

void UPComboComponent::HandlePrimaryAttackEnd()
{
	OnAttackEnd();
}

void UPComboComponent::OnComboWindowPressed()
{
	bSaveCombo = true;
}

void UPComboComponent::OnComboWindowOpen()
{
	bSaveCombo = false;
	OnComboWindow.AddDynamic(this, &UPComboComponent::OnComboWindowPressed);
}

void UPComboComponent::OnComboWindowClose()
{
	OnComboWindow.RemoveAll(this);
	
	if (!bSaveCombo)
	{
		if (PlayerAnimInstance)
		{
			PlayerAnimInstance->StopAllMontages(0.2f);
		}
			
	}
}

// =============================================================================================================
// ----------------- Executors -----------------
// =============================================================================================================

void UPComboComponent::OnAttackEnd() 
{
	ComboEnd.Broadcast();
}

void UPComboComponent::DoHealing()
{
	if (!OwningPlayer || !OwningPlayer->GetDamageable()) return;

	OwningPlayer->GetDamageable()->IncreaseHealth(10.f);
	ComboEnd.Broadcast();
}


// =============================================================================================================
// ----------------- Delegates -----------------
// =============================================================================================================

void UPComboComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("Heal"))
	{
		DoHealing();
	}
	else if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowOpen();
	}
}

void UPComboComponent::OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowClose();
	}
}
