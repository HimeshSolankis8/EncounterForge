// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Player/Combat/PlayerCombatComponent.h"
#include "KismetAnimationLibrary.h"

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
