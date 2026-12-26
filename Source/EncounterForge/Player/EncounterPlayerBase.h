// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/EncounterCharacterBase.h"
#include "Data/PlayerDataTypes.h"
#include "Data/PlayerDefination.h"
#include "EncounterPlayerBase.generated.h"

/**
 * 
 */

class UInputAction;
class UAnimMontage;
class UPlayerActionComponent;

struct FInputActionValue;

UCLASS()
class ENCOUNTERFORGE_API AEncounterPlayerBase : public AEncounterCharacterBase
{
	GENERATED_BODY()

public:

	AEncounterPlayerBase();

protected:
	
	virtual void HandleOnHitReceived(FVector ImpactPoint) override;
	virtual void HandleOnDead() override;


protected:
	virtual void BeginPlay() override;

public:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;


private: // Varaibles & Functions

	UPROPERTY()
	EPlayerActionStates CurActionState = EPlayerActionStates::EPAS_Unoccupied;

public: // Varaibles & Functions
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Aurora Animation")
	TObjectPtr<UAnimMontage> HitReactMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Aurora Animation")
	TObjectPtr<UAnimMontage> DeathMontage{};

	UPROPERTY(EditAnywhere, Category = "Defination")
	UPlayerDefination* PlayerDefination;

	UFUNCTION(BlueprintPure, Category = "Status")
	FORCEINLINE EPlayerActionStates GetCurrentActionState() const { return CurActionState; }

	UFUNCTION()
	void OnActionStateChanged(EPlayerActionStates NewState);


public: // Components

	/*
	 * Engine Compos
	 */
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class USpringArmComponent> CameraBoom;
	
	
	/*
	 * Encounter Compos
	 */

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	UPlayerActionComponent* ActionComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UDodgeComponent* DodgeComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UBlockComponent* BlockComponent;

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
