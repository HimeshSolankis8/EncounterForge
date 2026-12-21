// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/Archetypes/VeyrathRegular.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "Components/WidgetComponent.h"
#include "EncounterForge/Widgets/HealthWidget.h"

AVeyrathRegular::AVeyrathRegular()
{

	// Component
	HealthBarComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBar"));
	HealthBarComponent->SetupAttachment(GetRootComponent());

	HealthBarComponent->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBarComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HealthBarComponent->SetPivot(FVector2D(0.5f, 0.5f));
	HealthBarComponent->SetDrawAtDesiredSize(true);

}

void AVeyrathRegular::BeginPlay()
{
	Super::BeginPlay();

	if (HealthBarComponent && HealthBarWidgetClass)
	{
		HealthBar = CreateWidget<UHealthWidget>(GetWorld(), HealthBarWidgetClass);

		if (HealthBar)
		{
			HealthBar->SetHealthChanged(GetDamageable()->GetHealth());

			HealthBarComponent->SetWidget(HealthBar);
		}
	}
}

void AVeyrathRegular::HandleOnHealthChanged_Implementation(float Percentage)
{
	Super::HandleOnHealthChanged_Implementation(Percentage);

	if (HealthBar)
	{
		HealthBar->SetHealthChanged(Percentage);
	}

}


void AVeyrathRegular::KickAttack()
{




}

void AVeyrathRegular::ComboAttack()
{
}

void AVeyrathRegular::HeavyAttack()
{
}

void AVeyrathRegular::GapCloserAttack()
{
}
