// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/Combat/PComboComponent.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "Animation/AnimInstance.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"

void UPComboComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwner())
	{
		OwningPlayer = Cast<AEncounterPlayerBase>(GetOwner());
		if (OwningPlayer)
		{
			PlayerAnimInstance = OwningPlayer->GetMesh()->GetAnimInstance();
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

void UPComboComponent::HandleHealing() const
{
	if (!OwningPlayer || !HealingMontage) return;

	if (PlayerAnimInstance)
	{
		OwningPlayer->PlayAnimMontage(HealingMontage);
	}

}

void UPComboComponent::HandleComboStart()
{
	if (!OwningPlayer || ComboMontages.IsEmpty()) return;

	if (PlayerAnimInstance)
	{
		UAnimMontage* CurAttack = ComboMontages[FMath::RandRange(0, ComboMontages.Num() - 1)];
		
		OwningPlayer->PlayAnimMontage(CurAttack);
		FOnMontageEnded PrimaryAttackEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
			[this](UAnimMontage* NewMontage, bool bInterrupted)
			{
				HandleComboEnd();
			});
		// Must be called AFTER Montage_Play
		PlayerAnimInstance->Montage_SetEndDelegate(PrimaryAttackEndDelegate, CurAttack);
	}
}

void UPComboComponent::HandleComboSave() const
{
	OnComboWindow.Broadcast();
}

// =============================================================================================================
// ----------------- Executors -----------------
// =============================================================================================================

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

void UPComboComponent::OnJumpAttack() const
{
	if (!OwningPlayer || !AirSwingMontage || !PlayerAnimInstance) return;

	OwningPlayer->PlayAnimMontage(AirSwingMontage);
	FOnMontageEnded JumpAttackEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
		[this](UAnimMontage* NewMontage, bool bInterrupted)
		{
			OnComboEnd();
		});
	// Must be called AFTER Montage_Play
	PlayerAnimInstance->Montage_SetEndDelegate(JumpAttackEndDelegate, AirSwingMontage);
}

void UPComboComponent::HandleComboEnd() const
{
	OnComboEnd();
}

void UPComboComponent::OnComboEnd() const
{
	ComboEnd.Broadcast();
}

void UPComboComponent::DoHealing() const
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
