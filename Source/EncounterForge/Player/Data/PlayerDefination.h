// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PlayerDefination.generated.h"

/**
 * 
 */

class UAnimMontage;


UCLASS()
class ENCOUNTERFORGE_API UPlayerDefination : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:

	// Attributes

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	float MaxHealth{ 100.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	float MaxStamina{ 100.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	float MaxBlockArmor{ 100.f };
	


	// Stamina

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stamina")
	float StaminaRegeneratePerSecond{ 10.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stamina")
	float StaminaRegeneDelay{ 2.f };


	// Combat

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float HitTraceRadius{ 20.f };


	// Data 

	UPROPERTY(EditAnywhere, Category = "Data")
	TObjectPtr<UDataTable> DodgeTable;



	// Character Movement Component

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Movement")
	float NormalSpeed{ 400.f };



	// Animation

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> DeathMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> PrimaryComboMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> AirSlashMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HealingMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> DodgeMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> BlockStartMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> BlockEndMontage{};




	
};
