// Fill out your copyright notice in the Description page of Project Settings.


#include "EncounterForge/Enemy/Archetypes/VeyrathRegular.h"
#include "EncounterForge/Enemy/Combat/EnemyCombatComponent.h"
#include "EncounterForge/Combat/Damageable/DamageableComponent.h"
#include "Components/WidgetComponent.h"
#include "KismetAnimationLibrary.h"
#include "Animation/AnimInstance.h"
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

void AVeyrathRegular::HandleOnHealthChanged(float Percentage)
{
	Super::HandleOnHealthChanged(Percentage);

	if (HealthBar)
	{
		HealthBar->SetHealthChanged(Percentage);
	}

}


UAnimInstance* AVeyrathRegular::GetEnemyAnimInstance()
{
	return GetMesh()->GetAnimInstance();
}

void AVeyrathRegular::KickAttack()
{
	if (!EnemyDefination || !GetEnemyAnimInstance())
	{
		OnAttackEnd.Broadcast();
		return;
	}

	UAnimMontage* Kick = EnemyDefination->AttackMontages.FindRef(TEXT("Kick"));
	FDamageInfo thisDamageInfo;
	thisDamageInfo.DamageAmount = 20.f;
	thisDamageInfo.DamageCauser = this;
	thisDamageInfo.DamageType = EDamageType::EDT_Melee;
	thisDamageInfo.DamageResponse = EDamageResponses::EDR_HitReact;
	thisDamageInfo.bCanBeBlocked = true;
	thisDamageInfo.bCanBeParried = true;

	if (Kick)
	{
		GetEnemyCombat()->InitializeAttackObject(thisDamageInfo);
		PlayAnimMontage(Kick);

		FOnMontageEnded KickEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
			[this](UAnimMontage* NewMontage, bool bInterrupted)
			{
				OnAttackEnd.Broadcast();
			});


		// Must be called AFTER Montage_Play
		GetEnemyAnimInstance()->Montage_SetEndDelegate(KickEndDelegate, Kick);
	}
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
