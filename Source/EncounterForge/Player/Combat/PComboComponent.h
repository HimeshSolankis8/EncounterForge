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

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UPComboComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnComboEnd ComboEnd;

protected:
	virtual void BeginPlay() override;


private: // References

	TObjectPtr<class AEncounterPlayerBase> OwningPlayer;
	UAnimInstance* PlayerAnimInstance;
	
public: // Animations
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HealingMontage{};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TArray<UAnimMontage*> ComboMontages;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> AirSwingMontage{};

public: // Inputing Handling Functions

	UFUNCTION()
	void HandleHealing() const;

	UFUNCTION()
	void HandleComboStart();
	
	UFUNCTION()
	void HandleComboSave() const;
	
	void OnJumpAttack() const;

private: // Attacks & Abilities
	
	bool bSaveCombo = false;
	
	void OnComboEnd() const;
	void DoHealing() const;

	FOnComboWindow OnComboWindow;
	
	void OnComboWindowOpen();
	void OnComboWindowClose();
	
	UFUNCTION()
	void OnComboWindowPressed();

	UFUNCTION()
	void HandleComboEnd() const;
	
	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);

	UFUNCTION()
	void OnNotifyEnd(FName NotifyName, const FBranchingPointNotifyPayload& Payload);
	
	

	

	
	
	
	
};
