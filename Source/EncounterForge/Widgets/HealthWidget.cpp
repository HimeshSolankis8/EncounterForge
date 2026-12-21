// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Widgets/HealthWidget.h"
#include "Components/ProgressBar.h"

void UHealthWidget::SetHealthChanged(float Percent)
{
	HealthBar->SetPercent(Percent);
}
