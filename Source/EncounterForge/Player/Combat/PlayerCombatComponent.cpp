// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/Combat/PlayerCombatComponent.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "EncounterForge/Player/Data/PlayerDefination.h"
#include "KismetAnimationLibrary.h"
#include "Animation/AnimInstance.h"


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

}
void UPlayerCombatComponent::OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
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
