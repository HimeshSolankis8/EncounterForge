// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Widgets/StaminaWidget.h"
#include "Components/ProgressBar.h"


void UStaminaWidget::SetStaminaChanged(float Percent) 
{
	StaminaBar->SetPercent(Percent);
}
