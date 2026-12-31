// Fill out your copyright notice in the Description page of Project Settings.


#include "PAbilitiesComponent.h"

#include "EncounterForge/Combat/AOE/AOE.h"
#include "EncounterForge/Player/EncounterPlayerBase.h"
#include "GameFramework/CharacterMovementComponent.h"


void UPAbilitiesComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetOwner())
	{
		Player = Cast<AEncounterPlayerBase>(GetOwner());
		if (Player)
		{
			AnimInstance = Player->GetMesh()->GetAnimInstance();
			if (AnimInstance)
			{
				AnimInstance->OnPlayMontageNotifyBegin.AddUniqueDynamic(this, &ThisClass::OnNotifyBegin);
			}
		}
	}
}

bool UPAbilitiesComponent::CanActivateAbility() const
{
	if (!Player || !AnimInstance || CurrentActiveAbility != EPlayerAbilities::EPA_None)
	{
		return false;
	}
	return true;
}

bool UPAbilitiesComponent::AbilityInput(EPlayerAbilities PlayAbilty)
{
	if (!CanActivateAbility() || PlayAbilty == EPlayerAbilities::EPA_None) return false;
	
	bool bAbilityActivated = false;
	
	if (PlayAbilty == EPlayerAbilities::EPA_Dash)
	{
		bAbilityActivated = TryToActivate_Dash();
	}
	else if (PlayAbilty == EPlayerAbilities::EPA_TwinSoul)
	{
		bAbilityActivated = TryToActivate_TwinSoul();
	}
	else if (PlayAbilty == EPlayerAbilities::EPA_GVortex)
	{
		bAbilityActivated = TryToActivate_GVortex();
	}
	
	return bAbilityActivated;
}

void UPAbilitiesComponent::OnAbilityFinished() 
{
	CurrentActiveAbility = EPlayerAbilities::EPA_None;
	AbilityEnd.Broadcast();
}

// =============================================================================================================
// ----------------- DASH -----------------
// =============================================================================================================

bool UPAbilitiesComponent::TryToActivate_Dash()
{
	if (!Dash_AbilityMontage) return false;
	
	Player->PlayAnimMontage(Dash_AbilityMontage);
	FOnMontageEnded AbilityEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
		[this](UAnimMontage* NewMontage, bool bInterrupted)
		{
			OnAbilityFinished();
		});
	
	AnimInstance->Montage_SetEndDelegate(AbilityEndDelegate, Dash_AbilityMontage);
	
	Player->OnPushCharacterFinished.AddDynamic(this, &ThisClass::OnDashAbilityCompleted);
	CurrentActiveAbility = EPlayerAbilities::EPA_Dash;
	return true;
}

void UPAbilitiesComponent::ExecuteDash() 
{
	if (!Player) { OnAbilityFinished(); return; }
	
	const FVector ValidPushLocation =
		Player->GetFurthestValidLocationAlongRoute(
			Player->GetActorLocation(), 
			Player->GetPushToLocation(DashDistance)
			);
	
	Player->RotateToTarget(ValidPushLocation);
	Player->PushCharacter(Player->GetActorLocation(), ValidPushLocation, DashTime);
}

void UPAbilitiesComponent::OnDashAbilityCompleted() 
{
	Player->OnPushCharacterFinished.RemoveAll(this);
	OnAbilityFinished();
}

// =============================================================================================================
// ----------------- TWINSOUL -----------------
// =============================================================================================================

bool UPAbilitiesComponent::TryToActivate_TwinSoul()
{
	if (!AuroraCloneClass || AuroraClone) return false;
	
	if(TwinSoul_AbilityMontage)
	{
		Player->PlayAnimMontage(TwinSoul_AbilityMontage);
		FOnMontageEnded AbilityEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
		[this](UAnimMontage* NewMontage, bool bInterrupted)
		{
			OnAbilityFinished();
		});
		AnimInstance->Montage_SetEndDelegate(AbilityEndDelegate, TwinSoul_AbilityMontage);
		
		CurrentActiveAbility = EPlayerAbilities::EPA_TwinSoul;
		return true;
	}
	return false;
}

void UPAbilitiesComponent::ExecuteTwinsoul()
{
	if (USceneComponent* CSPT = Player->GetCloneSpawnPT())
	{
		const FVector Location = CSPT->GetComponentLocation();
		const FRotator Rotation = CSPT->GetComponentRotation();
		
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = Player;
		SpawnParams.Instigator = Player;
		SpawnParams.SpawnCollisionHandlingOverride =
			ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
		AuroraClone = GetWorld()->SpawnActor<AEncounterCharacterBase>
			(AuroraCloneClass, Location, Rotation, SpawnParams);
	}
}

// =============================================================================================================
// ----------------- GLACIAL VORTEX -----------------
// =============================================================================================================

bool UPAbilitiesComponent::TryToActivate_GVortex()
{
	if (!GVortex_AbilityMontage || !GVortexAOEClass) return false;
	
	if (GVortexAOE) GVortexAOE->Destroy();
	
	Player->PlayAnimMontage(GVortex_AbilityMontage);
	FOnMontageEnded AbilityEndDelegate = FOnMontageEnded::CreateWeakLambda(this,
	[this](UAnimMontage* NewMontage, bool bInterrupted)
	{
		OnGVortexAbilityCompleted();
	});
	AnimInstance->Montage_SetEndDelegate(AbilityEndDelegate, GVortex_AbilityMontage);
	Player->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	
	// Prepare GVortex AOE to Use on Execute
	
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = Player;
	SpawnParams.Instigator = Player;
	SpawnParams.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	GVortexAOE = GetWorld()->SpawnActor<AAOE>
		(GVortexAOEClass, Player->GetActorLocation(), Player->GetActorRotation(), SpawnParams);
	
	if (GVortexAOE)
	{
		const FName ChestSocket = FName("Chest");
		
		GVortexAOE->AttachToComponent(
			Player->GetMesh(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale,
			ChestSocket);
		
		GVortexAOE->AOE_DetectActors.AddDynamic(this, &ThisClass::GVortexAOE_GiveDamage);
	}

	Player->GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	CurrentActiveAbility = EPlayerAbilities::EPA_GVortex;
	return true;
}

void UPAbilitiesComponent::ExecuteGVortex()
{
	Player->GetCharacterMovement()->SetMovementMode(MOVE_Falling);
	if (GVortexAOE)
	{
		GVortexAOE->Trigger();
	}
}

void UPAbilitiesComponent::GVortexAOE_GiveDamage(TArray<AActor*> OutActors)
{
	for (AActor* HitActor : OutActors)
	{
		if (IDamageable* IDamage = Cast<IDamageable>(HitActor))
		{
			GVortexDamageInfo.bShouldForceInterrupt = true;
			GVortexDamageInfo.bShouldknockback = true;
			GVortexDamageInfo.DamageAmount = 100.f;
			GVortexDamageInfo.DamageType = EDamageType::EDT_Explosive;
			
			IDamage->TakeDamage(Player, GVortexDamageInfo, FVector::ZeroVector);
		}
	}
}

void UPAbilitiesComponent::OnGVortexAbilityCompleted()
{
	Player->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	GVortexAOE->AOE_DetectActors.RemoveAll(this);
	GVortexAOE = nullptr;
	OnAbilityFinished();
}

// =============================================================================================================
// ----------------- Handles -----------------
// =============================================================================================================

void UPAbilitiesComponent::OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload)
{
	if (NotifyName == TEXT("ExecuteDASH"))
	{
		ExecuteDash();
	}
	else if (NotifyName == TEXT("ExecuteTWINSOUL"))
	{
		ExecuteTwinsoul();
	}
	else if (NotifyName == TEXT("ExecuteGVORTEX"))
	{
		ExecuteGVortex();
	}
		
}




