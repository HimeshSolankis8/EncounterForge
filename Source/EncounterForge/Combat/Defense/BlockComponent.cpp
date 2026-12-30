// Fill out your copyright notice in the Description page of Project Settings.


#include "BlockComponent.h"
#include "EncounterForge/Combat/EncounterCharacterBase.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"


void UBlockComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetOwner())
	{
		Chr = Cast<AEncounterCharacterBase>(GetOwner());
		AnimInstance = Chr->GetMesh()->GetAnimInstance();
	}
	
	if (Chr && AnimInstance)
	{
		AnimInstance->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &UBlockComponent::OnNotifyBegin);
	}
}

void UBlockComponent::HandleBlockStart()
{
	if (!Chr || !AnimInstance || !StartBlockMontage || CurrentBlockingState != EBlockingState::EBS_NotBlocking) return;
	
	CurrentBlockingState = EBlockingState::EBS_TryToBlock;
	Chr->PlayAnimMontage(StartBlockMontage);
	
}

void UBlockComponent::HandleBlockEnd()
{
	if (!Chr || !AnimInstance || !EndBlockMontage) return;
	
	if (CurrentBlockingState == EBlockingState::EBS_TryToBlock)
	{
		CurrentBlockingState = EBlockingState::EBS_EndBlock;
		return;
	}
	else if (CurrentBlockingState == EBlockingState::EBS_BlockingLoop)
	{
		Chr->PlayAnimMontage(EndBlockMontage);
		
		BlockingEnd.Broadcast();
		CurrentBlockingState = EBlockingState::EBS_NotBlocking;
		return;
	}
}

void UBlockComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("Blocking"))
	{
		if (CurrentBlockingState == EBlockingState::EBS_EndBlock)
		{
			CurrentBlockingState = EBlockingState::EBS_NotBlocking;
			BlockingEnd.Broadcast();
			return;
		}
		else if (CurrentBlockingState == EBlockingState::EBS_TryToBlock)
		{
			CurrentBlockingState = EBlockingState::EBS_BlockingLoop;
			
			if (AEncounterPlayerBase* Player = Cast<AEncounterPlayerBase>(GetOwner()))
			{
				// Player->OnActionStateChanged(EPlayerActionStates::EPAS_Blocking);
				return;
			}
			return;
		}
	}
}

bool UBlockComponent::CanBlockAttack(bool bIsAttackBlockable) const
{
	if (bIsBlocking && bIsAttackBlockable)
	{
		return true;
	}
	return false;
}

void UBlockComponent::HandleBlockedAttack(bool bCanParry, AActor* DamageCauser, float DamageAmount)
{
	DecreasePoise(DamageAmount * 0.3f);
	
	if (Poise <= 0.f)
	{
		bIsBlocking = false;
		OnPoiseCracked.Broadcast();
	}
	else
	{
		OnBlocking.Broadcast(bCanParry, DamageCauser);
	}
}

float UBlockComponent::DecreasePoise(float Amount)
{
	return 0.f;
}

float UBlockComponent::IncreasePoise(float Amount)
{
	return 0.f;
}
