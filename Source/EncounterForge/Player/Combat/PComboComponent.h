// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PComboComponent.generated.h"



class UAnimMontage;


 /**
  *  Delegates
  */

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnComboEnd);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnComboWindow);

UCLASS()
class ENCOUNTERFORGE_API UPComboComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPComboComponent();
	
	FOnComboEnd ComboEnd;
	FOnComboWindow OnComboWindow;
	
	UFUNCTION()
	void OnComboWindowPressed();


protected:
	virtual void BeginPlay() override;


private: // References

	TObjectPtr<class AEncounterPlayerBase> OwningPlayer;
	
	TObjectPtr<UAnimInstance> PlayerAnimInstance;
	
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

	
private: // Attacks & Abilities
	
	bool bSaveCombo = false;
	
	void OnAttackEnd();
	void DoHealing();

	void OnComboWindowOpen();
	
	void OnComboWindowClose();
	
	

	

	
	
	
	
};
