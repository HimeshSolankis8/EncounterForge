// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EncounterForge/Player/Data/PlayerDataTypes.h"
#include "PlayerActionComponent.generated.h"



class UAnimMontage;


 /**
  *  Delegates
  */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActionStateChanged, EPlayerActionStates, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnComboWindow);

UCLASS()
class ENCOUNTERFORGE_API UPlayerActionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlayerActionComponent();

	UPROPERTY(BlueprintAssignable)
	FOnActionStateChanged OnActionStateChanged;

	UPROPERTY(BlueprintAssignable)
	FOnComboWindow OnComboWindow;
	
	UFUNCTION()
	void OnComboWindowPressed();


protected:
	virtual void BeginPlay() override;


private: // References

	TObjectPtr<class AEncounterPlayerBase> OwningPlayer;
	
	TObjectPtr<class UAnimInstance> PlayerAnimInstance;
	
	TObjectPtr<class UCombatComponent> CombatComponent;

	
public: // Animations
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HealingMontage{};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> PrimaryComboMontages;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> AirSwingMontage{};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> ChargedSwingMontage{};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TMap<FName, UAnimMontage*> AbilityMontages;
	
	// Montage Delegates

	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);

	UFUNCTION()
	void OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload);
	

public: // Inputing Handling Functions

	UFUNCTION()
	void HandleHealing();

	UFUNCTION()
	void HandlePrimaryAttackStart();

	UFUNCTION()
	void HandleJumpAttack();

	UFUNCTION()
	void HandlePrimaryAttackCombo();

	UFUNCTION()
	void HandlePrimaryAttackEnd();
	
	UFUNCTION()
	bool AbilityInput(EPlayerAbilities PlayAbilty);


	
private: // Attacks & Abilities
	
	bool bSaveCombo = false;
	
	void OnAttackEnd() const;
	
	void OnComboWindowOpen();
	
	void OnComboWindowClose();
	
	void ExecuteDash();
	void ExecuteGVortex();
	void ExecuteTwinsoul();
	
	void DoHealing();
	
	
	UFUNCTION()
	void OnDashDone();
	
	EPlayerAbilities CurrentAbility = EPlayerAbilities::EPA_None;
	
	
};
