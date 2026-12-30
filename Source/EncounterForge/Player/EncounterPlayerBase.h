// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Combat/EncounterCharacterBase.h"
#include "Data/PlayerDataTypes.h"
#include "EncounterPlayerBase.generated.h"

/**
 * 
 */

class UInputAction;
class UAnimMontage;

struct FInputActionValue;

UCLASS()
class ENCOUNTERFORGE_API AEncounterPlayerBase : public AEncounterCharacterBase
{
	GENERATED_BODY()

public:

	AEncounterPlayerBase();

protected: // Parent Override
	
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;;
	
	virtual void HandleOnHitReceived(bool bShouldKnockback, FVector ImpactPoint) override;
	virtual void HandleOnDead() override;
	virtual void HandleOnHitDetectionCompleted(bool bSuccess, TArray<FHitResult>& HitResults) override;
	
	virtual bool TakeDamage(AActor* DamageCauser, const FDamageInfo& DamageInfo, FVector ImpactPoint) override;
	
protected: // Components
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<class USpringArmComponent> CameraBoom;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> CloneSpawnPT;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UPComboComponent* ComboComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UPAbilitiesComponent* AbilityComponent;
	
	UFUNCTION()
	void HandleAbilityEnd();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UDodgeComponent* DodgeComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UBlockComponent* BlockComponent;
	
	UFUNCTION()
	void HandleOnBlockEnd();

private: // Player Actions

	UPROPERTY()
	EPlayerActionStates CurActionState = EPlayerActionStates::EPAS_Unoccupied;
	
	

public: // Player Actions
	
	UFUNCTION(BlueprintCallable, Category = "PlayerAction")
	void OnComboComplete();
	
	UFUNCTION(BlueprintPure, Category = "PlayerAction")
	FORCEINLINE EPlayerActionStates GetCurrentActionState() const { return CurActionState; }
	
	UFUNCTION(BlueprintCallable, Category = "PlayerAction")
	FORCEINLINE USceneComponent* GetCloneSpawnPT() const { return CloneSpawnPT; }
	
	
public: // Player Animations
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "A Player Animations")
	TObjectPtr<UAnimMontage> HitReactMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "A Player Animations")
	TObjectPtr<UAnimMontage> DeathMontage{};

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
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AbilityInputDASH;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AbilityInputTWINSOUL;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AbilityInputGVORTEX;

	void MoveForward(const FInputActionValue& Value);
	void MoveRight(const FInputActionValue& Value);
	void JumpSprint(const FInputActionValue& Value);
	void MouseLook(const FInputActionValue& Value);
	void PrimaryAttackStart(const FInputActionValue& Value);
	void Dodge(const FInputActionValue& Value);
	void Healing(const FInputActionValue& Value);
	void BlockStart(const FInputActionValue& Value);
	void BlockEnd(const FInputActionValue& Value);
	void DASH(const FInputActionValue& Value);
	void TWINSOUL(const FInputActionValue& Value);
	void GVORTEX(const FInputActionValue& Value);
};
