// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/Combat/PlayerActionComponent.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "Animation/AnimInstance.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"


UPlayerActionComponent::UPlayerActionComponent()
{
}

void UPlayerActionComponent::BeginPlay()
{
	Super::BeginPlay();

	// Binding Delegates
	if (GetPlayerAnimInstance())
	{
		GetPlayerAnimInstance()->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &UPlayerActionComponent::OnNotifyBegin);
		GetPlayerAnimInstance()->OnPlayMontageNotifyEnd.AddUniqueDynamic(this, &UPlayerActionComponent::OnNotifyEnd);
	}
}


// =============================================================================================================
// ----------------- Input Handlers -----------------
// =============================================================================================================

void UPlayerActionComponent::HandleHealing(UAnimMontage* Montage)
{
	if (!GetPlayer() || !Montage) return;

	if (GetPlayerAnimInstance())
	{
		GetPlayer()->PlayAnimMontage(Montage);
	}

}

void UPlayerActionComponent::HandlePrimaryAttackStart(UAnimMontage* Montage)
{
	if (!GetPlayer() || !Montage) return;

	if (GetPlayerAnimInstance())
	{
		GetPlayer()->PlayAnimMontage(Montage);
		GetPlayerAnimInstance()->Montage_JumpToSection(FName("Combo"), Montage);

		FOnMontageEnded PrimaryAttackEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
			[this](UAnimMontage* NewMontage, bool bInterrupted)
			{
				HandlePrimaryAttackEnd();
			});

		// Must be called AFTER Montage_Play
		GetPlayerAnimInstance()->Montage_SetEndDelegate(PrimaryAttackEndDelegate, Montage);
	}
}

void UPlayerActionComponent::HandleJumpAttack(UAnimMontage* Montage)
{
	if (!GetPlayer() || !Montage || !GetPlayerAnimInstance()) return;

	GetPlayer()->PlayAnimMontage(Montage);

	FOnMontageEnded JumpAttackEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
		[this](UAnimMontage* NewMontage, bool bInterrupted)
		{
			OnAttackEnd();
		});

	// Must be called AFTER Montage_Play
	GetPlayerAnimInstance()->Montage_SetEndDelegate(JumpAttackEndDelegate, Montage);
}

void UPlayerActionComponent::HandlePrimaryAttackCombo()
{
	OnComboWindow.Broadcast();
}

void UPlayerActionComponent::HandlePrimaryAttackEnd()
{
	OnAttackEnd();
}

void UPlayerActionComponent::OnAttackEnd()
{
	OnActionStateChanged.Broadcast(EPlayerActionStates::EPAS_Unoccupied);
}

void UPlayerActionComponent::OnComboWindowPressed()
{
	bSaveCombo = true;
}

void UPlayerActionComponent::OnComboWindowOpen()
{
	bSaveCombo = false;
	OnComboWindow.AddDynamic(this, &UPlayerActionComponent::OnComboWindowPressed);
}

void UPlayerActionComponent::OnComboWindowClose()
{
	OnComboWindow.RemoveAll(this);
	
	if (!bSaveCombo)
	{
		if (GetPlayerAnimInstance())
		{
			GetPlayerAnimInstance()->StopAllMontages(0.2f);
		}
			
	}
}


// =============================================================================================================
// ----------------- Delegates -----------------
// =============================================================================================================

void UPlayerActionComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("Heal"))
	{
		if (!GetPlayer() || !GetPlayer()->GetDamageable()) return;

		GetPlayer()->GetDamageable()->IncreaseHealth(10.f);
		OnActionStateChanged.Broadcast(EPlayerActionStates::EPAS_Unoccupied);

	}
	else if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowOpen();
	}

}

void UPlayerActionComponent::OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowClose();
	}
}




// =============================================================================================================
// ----------------- Getters & Setters -----------------
// =============================================================================================================

AEncounterPlayerBase* UPlayerActionComponent::GetPlayer()
{
	if (!GetOwner()) return nullptr;

	return Cast<AEncounterPlayerBase>(GetOwner());
}

UAnimInstance* UPlayerActionComponent::GetPlayerAnimInstance()
{
	if (!GetOwner() || !GetPlayer()) return nullptr;

	return GetPlayer()->GetMesh()->GetAnimInstance();
}
