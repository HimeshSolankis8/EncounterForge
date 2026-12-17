// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/BaseCombatComponent.h"
#include "EncounterForge/Player/Data/DodgeData.h"
#include "EncounterForge/Player/Data/PlayerDataTypes.h"
#include "PlayerCombatComponent.generated.h"

/**
 *  
 */
class UAnimMontage;

 /**
  *  Delegates
  */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActionStateChanged, EPlayerActionStates, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBlockingEnd);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnComboWindow);


UENUM(BlueprintType)
enum class EBlockingState : uint8
{
	EBS_NotBlocking   UMETA(DisplayName = "NotBlocking"),
	EBS_TryToBlock   UMETA(DisplayName = "TryToBlock"),
	EBS_EndBlock   UMETA(DisplayName = "EndBlock"),
	EBS_BlockingLoop   UMETA(DisplayName = "BlockingLoop"),

	EBS_MAX UMETA(Hidden)
};



UCLASS()
class ENCOUNTERFORGE_API UPlayerCombatComponent : public UBaseCombatComponent
{
	GENERATED_BODY()

public:
	UPlayerCombatComponent();

	UPROPERTY(BlueprintAssignable)
	FOnActionStateChanged OnActionStateChanged;

	UPROPERTY(BlueprintAssignable)
	FOnBlockingEnd OnBlockingEnd;

	UPROPERTY(BlueprintAssignable)
	FOnComboWindow OnComboWindow;


protected:
	virtual void BeginPlay() override;


public: // Dodge

	float GetDodgeDirection();

	FName GetDogdeName(float Angle);

	UPROPERTY(EditAnywhere, Category = "Data")
	TObjectPtr<UDataTable> DodgeTable;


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

public: // Inputing Handling Functions


	UFUNCTION()
	void HandleDodgeInput(UAnimMontage* Montage);

	UFUNCTION()
	void HandleBlockStart(UAnimMontage* Montage);

	UFUNCTION()
	void HandleBlockEnd(UAnimMontage* Montage);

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


	UPROPERTY()
	EBlockingState CurrentBlockingState = EBlockingState::EBS_NotBlocking;


	
};
