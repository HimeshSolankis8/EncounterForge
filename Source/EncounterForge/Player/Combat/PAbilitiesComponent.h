// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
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
	
	
private:
	EPlayerAbilities CurrentActiveAbility = EPlayerAbilities::EPA_None;
	
	class AEncounterPlayerBase* Player;
	UAnimInstance* AnimInstance;
	
	bool CanActivateAbility() const;
	
	bool TryToActivate_Dash();
	bool TryToActivate_TwinSoul();
	bool TryToActivate_GVortex();
	
	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);

public: 
	
	UFUNCTION()
	bool AbilityInput(EPlayerAbilities PlayAbilty);
	
	void OnAbilityFinished();
	FOnAbilityEnd AbilityEnd;

public: // Dash Ability
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> Dash_AbilityMontage{};
	
	void ExecuteDash();
	
	UFUNCTION()
	void OnDashAbilityCompleted();
	
	
	
	
public: // Glacial Vortex Ability
	
	void ExecuteGVortex();
	void OnGVortexAbilityCompleted();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> GVortex_AbilityMontage{};
	
	UPROPERTY(EditAnywhere, Category = "Ability")
	TSubclassOf<class AAOE> GVortexAOEClass;
	
	AAOE* GVortexAOE;
	
public: // TwinSoul Ability
	
	void ExecuteTwinsoul();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> TwinSoul_AbilityMontage{};
	
	UPROPERTY(EditAnywhere, Category = "Ability")
	TSubclassOf<class AEncounterCharacterBase> AuroraCloneClass;
	
	AEncounterCharacterBase* AuroraClone;
	
};
