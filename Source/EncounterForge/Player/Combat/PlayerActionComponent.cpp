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
	if (GetOwner())
	{
		OwningPlayer = Cast<AEncounterPlayerBase>(GetOwner());
		
		if (OwningPlayer)
		{
			PlayerAnimInstance = OwningPlayer->GetMesh()->GetAnimInstance();
			
			if (PlayerAnimInstance)
			{
				PlayerAnimInstance->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &UPlayerActionComponent::OnNotifyBegin);
				PlayerAnimInstance->OnPlayMontageNotifyEnd.AddUniqueDynamic(this, &UPlayerActionComponent::OnNotifyEnd);
			}
		}
	}
}


// =============================================================================================================
// ----------------- Input Handlers -----------------
// =============================================================================================================

void UPlayerActionComponent::HandleHealing()
{
	if (!OwningPlayer || !HealingMontage) return;

	if (PlayerAnimInstance)
	{
		OwningPlayer->PlayAnimMontage(HealingMontage);
	}

}

void UPlayerActionComponent::HandlePrimaryAttackStart()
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

void UPlayerActionComponent::HandleJumpAttack()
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

void UPlayerActionComponent::HandlePrimaryAttackCombo()
{
	OnComboWindow.Broadcast();
}

void UPlayerActionComponent::HandlePrimaryAttackEnd()
{
	OnAttackEnd();
}

bool UPlayerActionComponent::AbilityInput(EPlayerAbilities PlayAbilty)
{
	if (!OwningPlayer || !PlayerAnimInstance || CurrentAbility == EPlayerAbilities::EPA_None || PlayAbilty == EPlayerAbilities::EPA_None)
	{
		OnAttackEnd();
		return false;
	}
	
	FName AbilityName = TEXT("None");
	
	switch (PlayAbilty)
	{
	case EPlayerAbilities::EPA_Dash:
		AbilityName = TEXT("Dash");
		CurrentAbility = EPlayerAbilities::EPA_Dash;
		break;
		
	case EPlayerAbilities::EPA_TwinSoul:
		AbilityName = TEXT("TwinSoul");
		CurrentAbility = EPlayerAbilities::EPA_TwinSoul;
		break;
		
	case EPlayerAbilities::EPA_GVortex:
		AbilityName = TEXT("GVortex");
		CurrentAbility = EPlayerAbilities::EPA_GVortex;
		break;
	}
	
	if (UAnimMontage* AbilityMontage = AbilityMontages.FindRef(AbilityName))
	{
		OwningPlayer->PlayAnimMontage(AbilityMontage);
	}
	return false;
}

void UPlayerActionComponent::OnAttackEnd() const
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
		if (PlayerAnimInstance)
		{
			PlayerAnimInstance->StopAllMontages(0.2f);
		}
			
	}
}

// =============================================================================================================
// ----------------- Executors -----------------
// =============================================================================================================

void UPlayerActionComponent::DoHealing()
{
	if (!OwningPlayer || !OwningPlayer->GetDamageable()) return;

	OwningPlayer->GetDamageable()->IncreaseHealth(10.f);
	OnActionStateChanged.Broadcast(EPlayerActionStates::EPAS_Unoccupied);
}

void UPlayerActionComponent::ExecuteDash()
{
	
}

void UPlayerActionComponent::ExecuteTwinsoul()
{
	
}

void UPlayerActionComponent::ExecuteGVortex()
{
	
}


// =============================================================================================================
// ----------------- Delegates -----------------
// =============================================================================================================

void UPlayerActionComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("Heal"))
	{
		DoHealing();
	}
	else if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowOpen();
	}
	else if (NotifyName == TEXT("ExecuteAbility"))
	{
		if (CurrentAbility == EPlayerAbilities::EPA_None)
		{
			OnAttackEnd();
			return;
		}
	
		switch (CurrentAbility)
		{
		case EPlayerAbilities::EPA_Dash:
			ExecuteDash();
			return;
		case EPlayerAbilities::EPA_TwinSoul:
			ExecuteTwinsoul();
			return;
		case EPlayerAbilities::EPA_GVortex:
			ExecuteGVortex();
			return;
		}
	}
}

void UPlayerActionComponent::OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("SaveAttack"))
	{
		OnComboWindowClose();
	}
}
