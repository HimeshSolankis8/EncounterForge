// Fill out your copyright notice in the Description page of Project Settings.


#include "BlockComponent.h"
#include "EncounterForge/Combat/EncounterCharacterBase.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"


// Sets default values for this component's properties
UBlockComponent::UBlockComponent()
{
}


// Called when the game starts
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
				Player->OnActionStateChanged(EPlayerActionStates::EPAS_Blocking);
				return;
			}
			return;
		}
	}
}

void UBlockComponent::SetBlockingMontages(UAnimMontage* Start, UAnimMontage* End)
{
	StartBlockMontage = Start;
	EndBlockMontage = End;
}
