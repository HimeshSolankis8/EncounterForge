// Fill out your copyright notice in the Description page of Project Settings.


#include "DodgeComponent.h"

#include "KismetAnimationLibrary.h"
#include "EncounterForge/Combat/EncounterCharacterBase.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "EncounterForge/Player/Data/DodgeData.h"


// Sets default values for this component's properties
UDodgeComponent::UDodgeComponent()
{
}

void UDodgeComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (ACharacter* Chr = Cast<ACharacter>(GetOwner()))
	{
		if (Chr->GetMesh()->GetAnimInstance())
		{
			Chr->GetMesh()->GetAnimInstance()
			->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &UDodgeComponent::OnNotifyBegin);
		}
	}
}

bool UDodgeComponent::ExecuteDodge() const
{
	if (!DodgeMontage) return false;

	FName DodgeName = FName(GetDogdeName(GetDodgeDirection()));
	
	if (ACharacter* Chr = Cast<ACharacter>(GetOwner()))
	{
		if (Chr->GetMesh()->GetAnimInstance())
		{
			Chr->PlayAnimMontage(DodgeMontage, 1.f, DodgeName);
			return true;
		}
	}
	return false;
}

float UDodgeComponent::GetDodgeDirection() const
{
	if (!GetOwner()) return 0.f;

	return UKismetAnimationLibrary::CalculateDirection(GetOwner()->GetVelocity(), GetOwner()->GetActorRotation());
}

FName UDodgeComponent::GetDogdeName(float Angle) const
{
	if (!DodgeTable) return FName("BWD");
	
	for (const FName& RowName : DodgeTable->GetRowNames())
	{
		const FDodgeData* DodgeDirection = DodgeTable->FindRow<FDodgeData>(RowName, TEXT("DodgeDirectionLoop"));

		if (Angle >= DodgeDirection->GreaterThan && 
			Angle < DodgeDirection->LessThan)
		{
			return DodgeDirection->DirectionName;
		}
		continue;
	}
	return FName("BWD");
}

void UDodgeComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("DodgeEnd"))
	{
		if (AEncounterPlayerBase* Chr = Cast<AEncounterPlayerBase>(GetOwner()))
		{
			// Chr->OnActionStateChanged(EPlayerActionStates::EPAS_Unoccupied);
		}
	}
}

