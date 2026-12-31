// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EncounterForge/Combat/Damageable/DamageInfo.h"
#include "PAbilitiesComponent.generated.h"

UENUM(BlueprintType)
enum class EPlayerAbilities : uint8
{
	EPA_None   UMETA(DisplayName = "None"),
	EPA_Dash       UMETA(DisplayName = "Dash"),
	EPA_TwinSoul    UMETA(DisplayName = "TwinSoul"),
	EPA_GVortex UMETA(DisplayName = "GVortex"),
    
	EPA_MAX UMETA(Hidden)
};

// Delegate
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAbilityEnd);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UPAbilitiesComponent : public UActorComponent
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	
public: 
	
	UFUNCTION()
	bool AbilityInput(EPlayerAbilities PlayAbilty);
	
	UPROPERTY(BlueprintAssignable)
	FOnAbilityEnd AbilityEnd;
	
private:
	
	// Track on Whats the Current Active Ability to Perform Requested One. (Can be Changed Later as i come up with Better Ability Design)
	EPlayerAbilities CurrentActiveAbility = EPlayerAbilities::EPA_None;
	
	// References to Player & AnimInstance to Play Montage and Handle Ability MontageNotifies
	class AEncounterPlayerBase* Player;
	UAnimInstance* AnimInstance;
	
	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);
	
	
	// Check Whether Player Can Activate Requested Ability, and TryToActivate if its True then Ability
	// will be Activated and Performed its uniq logic.
	bool CanActivateAbility() const;
	bool TryToActivate_Dash();
	bool TryToActivate_TwinSoul();
	bool TryToActivate_GVortex();
	
	
	// Callback that Broadcast AbilityEnd Delegate so Player Can do Whatever the End Ability.
	void OnAbilityFinished();

public:
	// ============================================================================== //
	// Dash
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> Dash_AbilityMontage{};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dash")
	float DashDistance = 600.f;
	
	// ============================================================================== //
	// Glacial Vortex 
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> GVortex_AbilityMontage{};
	
	UPROPERTY(EditAnywhere, Category = "Glacial Vortex")
	TSubclassOf<class AAOE> GVortexAOEClass;
	
	UPROPERTY(EditAnywhere, Category = "Glacial Vortex")
	FDamageInfo GVortexDamageInfo;
	
	// ============================================================================== //
	// TwinSoul
  
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> TwinSoul_AbilityMontage{};
	
	UPROPERTY(EditAnywhere, Category = "TwinSoul")
	TSubclassOf<class AEncounterCharacterBase> AuroraCloneClass;
	
	
private: 
	// ============================================================================== //
	// Dash
	
	const float DashTime = 0.4f;
	
	void ExecuteDash();
	
	UFUNCTION()
	void OnDashAbilityCompleted();
	
	// ============================================================================== //
	// Glacial Vortex 
	
	void ExecuteGVortex();
	void OnGVortexAbilityCompleted();
	
	/* Reference to Activated AOE Object, So It can be Destroy Later */
	AAOE* GVortexAOE;
	
	UFUNCTION()
	void GVortexAOE_GiveDamage(TArray<AActor*> OutActors);
	
	// ============================================================================== //
	// TwinSoul
	void ExecuteTwinsoul();
	
	/* Reference to Clone Aurora */
	AEncounterCharacterBase* AuroraClone;
};
