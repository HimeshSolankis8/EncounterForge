// Fill out your copyright notice in the Description page of Project Settings.


#include "Combat.h"

// Add default functionality here for any IIAttack functions that are not pure virtual.

FTracingLocation2V ICombat::GetPrimaryTracingLocation_Implementation()
{
	return FTracingLocation2V();
}

FTracingLocation2V ICombat::GetSecondaryTracingLocation_Implementation()
{
	return FTracingLocation2V();
}

ETeamType ICombat::GetTeam_Implementation()
{
	return ETeamType();
}

void ICombat::OnDeathEnd_Implementation()
{
}
