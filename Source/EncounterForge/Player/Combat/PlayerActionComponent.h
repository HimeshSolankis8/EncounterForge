// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EncounterForge/Player/Data/DodgeData.h"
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


protected:
	virtual void BeginPlay() override;


public: // Delegates

	UFUNCTION()   // required for AddDynamic
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);

	UFUNCTION()
	void OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload);

public: // Helper

	UFUNCTION()
	class AEncounterPlayerBase* GetPlayer();

	UFUNCTION()
	class UAnimInstance* GetPlayerAnimInstance();
	
public: // Animations
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> PrimaryComboMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> AirSlashMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HealingMontage{};

public: // Inputing Handling Functions

	UFUNCTION()
	void HandleHealing(UAnimMontage* Montage);

	UFUNCTION()
	void HandlePrimaryAttackStart(UAnimMontage* Montage);

	UFUNCTION()
	void HandleJumpAttack(UAnimMontage* Montage);

	UFUNCTION()
	void HandlePrimaryAttackCombo();

	UFUNCTION()
	void HandlePrimaryAttackEnd();


public: // Attacks

	
	bool bSaveCombo = false;


	UFUNCTION()
	void OnAttackEnd();

	UFUNCTION()
	void OnComboWindowPressed();

	UFUNCTION()
	void OnComboWindowOpen();

	UFUNCTION()
	void OnComboWindowClose();

private:
	
	/*
	UPROPERTY()
	EBlockingState CurrentBlockingState = EBlockingState::EBS_NotBlocking;
	*/

	
};
