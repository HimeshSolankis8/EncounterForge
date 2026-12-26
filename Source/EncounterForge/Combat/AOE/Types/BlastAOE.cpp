// Fill out your copyright notice in the Description page of Project Settings.


#include "BlastAOE.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Particles/ParticleSystem.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"


// Sets default values
ABlastAOE::ABlastAOE()
{
	
}

bool ABlastAOE::Trigger()
{
	if (!AOE) return false;
	
	if (AOE->bShouldDelayBeforeBlast)
	{
		GetWorld()->GetTimerManager().SetTimer(DelayBlast, this, &ABlastAOE::ExecuteAOE, AOE->DelayTime, false);
	}
	else
	{
		ExecuteAOE();
	}
	return true;
}

void ABlastAOE::ExecuteAOE()
{
	ActivateAOE();
	SpawnEffects();
	PlaySound();
}

void ABlastAOE::SpawnEffects()
{
	if (!AOE) return;
	
	if (AOE->BlastNiagara)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, AOE->BlastNiagara, GetActorLocation(), GetActorRotation());
		return;
	}
	else if (AOE->BlastParticle)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, AOE->BlastParticle, GetActorLocation(), GetActorRotation());
		return;
	}
	else
	{
		return;
	}
}

void ABlastAOE::PlaySound()
{
	if (!AOE && !AOE->BlastSound) return;
	
	UGameplayStatics::PlaySoundAtLocation(this, AOE->BlastSound, GetActorLocation());
	return;
}


