// Fill out your copyright notice in the Description page of Project Settings.


#include "IAttack.h"

// Add default functionality here for any IIAttack functions that are not pure virtual.

FTracingLocation2V IIAttack::GetPrimaryTracingLocation_Implementation()
{
	return FTracingLocation2V();
}

FTracingLocation2V IIAttack::GetSecondaryTracingLocation_Implementation()
{
	return FTracingLocation2V();
}
