// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/Combat/PlayerCombatComponent.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "EncounterForge/Player/Data/PlayerDefination.h"
#include "KismetAnimationLibrary.h"
#include "Animation/AnimInstance.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"


UPlayerCombatComponent::UPlayerCombatComponent()
{
}

void UPlayerCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// Binding Delegates
	if (GetPlayerAnimInstance())
	{
		GetPlayerAnimInstance()->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &UPlayerCombatComponent::OnNotifyBegin);
		GetPlayerAnimInstance()->OnPlayMontageNotifyEnd.AddUniqueDynamic(this, &UPlayerCombatComponent::OnNotifyEnd);
	}


}


// =============================================================================================================
// ----------------- Dodge -----------------
// =============================================================================================================

float UPlayerCombatComponent::GetDodgeDirection()
{
	if (!GetOwner()) return 0.f;

	return UKismetAnimationLibrary::CalculateDirection(GetOwner()->GetVelocity(), GetOwner()->GetActorRotation());
}

FName UPlayerCombatComponent::GetDogdeName(float Angle)
{

	for (const FName& RowName : DodgeTable->GetRowNames())
	{
		const FDodgeData* DodgeDirection = DodgeTable->FindRow<FDodgeData>(RowName, TEXT("DodgeDirectionLoop"));

		bool bShouldDodgeInThisDirection = Angle >= DodgeDirection->GreaterThan && Angle < DodgeDirection->LessThan;

		if (bShouldDodgeInThisDirection)
		{
			return DodgeDirection->DirectionName;
		}
		continue;
	}

	return FName("BWD");
}


// =============================================================================================================
// ----------------- Input Handlers -----------------
// =============================================================================================================


void UPlayerCombatComponent::HandleDodgeInput(UAnimMontage* Montage)
{
	if (!GetPlayer() || !Montage) return;

	FName DodgeName = FName(GetDogdeName(GetDodgeDirection()));

	if (GetPlayerAnimInstance())
	{
		GetPlayer()->PlayAnimMontage(Montage);
		GetPlayerAnimInstance()->Montage_JumpToSection(DodgeName, Montage);
	}

}

void UPlayerCombatComponent::HandleBlockStart(UAnimMontage* Montage)
{

	if (!GetPlayer() || !Montage || CurrentBlockingState != EBlockingState::EBS_NotBlocking) return;


	if (GetPlayerAnimInstance())
	{
		CurrentBlockingState = EBlockingState::EBS_TryToBlock;
		GetPlayer()->PlayAnimMontage(Montage);
	}

}

void UPlayerCombatComponent::HandleBlockEnd(UAnimMontage* Montage)
{
	if (!GetPlayer() || !Montage) return;

	if (CurrentBlockingState == EBlockingState::EBS_TryToBlock)
	{
		CurrentBlockingState = EBlockingState::EBS_EndBlock;

		return;
	}
	else if (CurrentBlockingState == EBlockingState::EBS_BlockingLoop)
	{
		if (GetPlayerAnimInstance())
		{
			GetPlayer()->PlayAnimMontage(Montage);
		}

		OnBlockingEnd.Broadcast();
		CurrentBlockingState = EBlockingState::EBS_NotBlocking;
	}

}

void UPlayerCombatComponent::HandleHealing(UAnimMontage* Montage)
{
	if (!GetPlayer() || !Montage) return;

	if (GetPlayerAnimInstance())
	{
		GetPlayer()->PlayAnimMontage(Montage);
	}

}

void UPlayerCombatComponent::HandlePrimaryAttackStart(UAnimMontage* Montage)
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

void UPlayerCombatComponent::HandleJumpAttack(UAnimMontage* Montage)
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

void UPlayerCombatComponent::HandlePrimaryAttackCombo()
{
	OnComboWindow.Broadcast();
}

void UPlayerCombatComponent::HandlePrimaryAttackEnd()
{
	OnAttackEnd();
}

void UPlayerCombatComponent::OnAttackEnd()
{
	OnActionStateChanged.Broadcast(EPlayerActionStates::EPAS_Unoccupied);
}

void UPlayerCombatComponent::OnComboWindowPressed()
{
	bSaveCombo = true;
}

void UPlayerCombatComponent::OnComboWindowOpen()
{
	bSaveCombo = false;
	OnComboWindow.AddDynamic(this, &UPlayerCombatComponent::OnComboWindowPressed);
}

void UPlayerCombatComponent::OnComboWindowClose()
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

void UPlayerCombatComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("DodgeEnd"))
	{
		OnActionStateChanged.Broadcast(EPlayerActionStates::EPAS_Unoccupied);
	}
	else if (NotifyName == TEXT("Blocking"))
	{
		if (CurrentBlockingState == EBlockingState::EBS_EndBlock)
		{
			CurrentBlockingState = EBlockingState::EBS_NotBlocking;
			OnBlockingEnd.Broadcast();
		}
		else if (CurrentBlockingState == EBlockingState::EBS_TryToBlock)
		{
			CurrentBlockingState = EBlockingState::EBS_BlockingLoop;
			OnActionStateChanged.Broadcast(EPlayerActionStates::EPAS_Blocking);
		}
	}
	else if (NotifyName == TEXT("Heal"))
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

void UPlayerCombatComponent::OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowClose();
	}
}




// =============================================================================================================
// ----------------- Getters & Setters -----------------
// =============================================================================================================

AEncounterPlayerBase* UPlayerCombatComponent::GetPlayer()
{
	if (!GetOwner()) return nullptr;

	return Cast<AEncounterPlayerBase>(GetOwner());
}

UAnimInstance* UPlayerCombatComponent::GetPlayerAnimInstance()
{
	if (!GetOwner() || !GetPlayer()) return nullptr;

	return GetPlayer()->GetMesh()->GetAnimInstance();
}
