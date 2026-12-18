// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Character/EncounterCharacterBase.h"
#include "Data/PlayerDataTypes.h"
#include "Data/PlayerDefination.h"
#include "EncounterPlayerBase.generated.h"

/**
 * 
 */

class UInputAction;
struct FInputActionValue;
class UPlayerCombatComponent;

UCLASS()
class ENCOUNTERFORGE_API AEncounterPlayerBase : public AEncounterCharacterBase
{
	GENERATED_BODY()

public:

	AEncounterPlayerBase();


	virtual void HandleOnHitReceived_Implementation(FVector ImpactPoint) override;
	virtual void HandleOnDead_Implementation() override;


protected:

	// Called when the game starts or when spawned
	void BeginPlay() override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


private: // Varaibles & Functions

	UPROPERTY()
	EPlayerActionStates CurActionState = EPlayerActionStates::EPAS_Unoccupied;

public: // Varaibles & Functions

	UPROPERTY(EditAnywhere, Category = "Defination")
	UPlayerDefination* PlayerDefination;

	UFUNCTION(BlueprintPure, Category = "Status")
	FORCEINLINE EPlayerActionStates GetCurrentActionState() const { return CurActionState; }

	UFUNCTION()
	void OnActionStateChanged(EPlayerActionStates NewState);


public: // Components

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class USpringArmComponent> CameraBoom;

	UPROPERTY()
	UPlayerCombatComponent* CombatComponent;


	UFUNCTION(BlueprintPure)
	UPlayerCombatComponent* GetPlayerCombatCompo() const;

	UFUNCTION()
	void HandleOnBlockEnd();


protected: // Inputs & Handles	

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveForwardAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveRightAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpSprintAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MouseLookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> DodgeAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> PrimaryAttackAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> HealingAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> BlockParryAction;

	void MoveForward(const FInputActionValue& Value);
	void MoveRight(const FInputActionValue& Value);
	void JumpSprint(const FInputActionValue& Value);
	void MouseLook(const FInputActionValue& Value);
	void PrimaryAttackStart(const FInputActionValue& Value);
	void Dodge(const FInputActionValue& Value);
	void Healing(const FInputActionValue& Value);
	void BlockStart(const FInputActionValue& Value);
	void BlockEnd(const FInputActionValue& Value);




	
};
