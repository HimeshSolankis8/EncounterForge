// Fill out your copyright notice in the Description page of Project Settings.


#include "OvertimeAOE.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Particles/ParticleSystem.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"


// Sets default values
AOvertimeAOE::AOvertimeAOE()
{

}

bool AOvertimeAOE::Trigger()
{
	if (!AOE) return false;
	
	GetWorld()->GetTimerManager().SetTimer(OvertimeAOE, this, &AOvertimeAOE::ExecuteAOE, 1/AOE->NumPulses, true);
	GetWorld()->GetTimerManager().SetTimer(DestroyAOE, this, &AOvertimeAOE::DestroyAOEOvertime, AOE->OvertimeDuration, false);
	return true;
}

void AOvertimeAOE::ExecuteAOE()
{
	ActivateAOE();
	SpawnEffects();
	PlaySound();
}

void AOvertimeAOE::DestroyAOEOvertime()
{
	GetWorld()->GetTimerManager().ClearTimer(OvertimeAOE);
	GetWorld()->GetTimerManager().ClearTimer(DestroyAOE);
	
	Destroy();
}

void AOvertimeAOE::SpawnEffects()
{
	if (!AOE) return;
	
	if (AOE->OvertimeNiagara)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, AOE->OvertimeNiagara, GetActorLocation(), GetActorRotation());
		return;
	}
	else if (AOE->OvertimeParticle)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, AOE->OvertimeParticle, GetActorLocation(), GetActorRotation());
		return;
	}
	else
	{
		return;
	}
}

void AOvertimeAOE::PlaySound()
{
	if (!AOE && !AOE->OvertimeSound) return;
	
	UGameplayStatics::PlaySoundAtLocation(this, AOE->OvertimeSound, GetActorLocation());

	return;
}




