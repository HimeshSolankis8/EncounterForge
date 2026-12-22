// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "EnemyDefination.generated.h"

/**
 * 
 */

class UAnimMontage;


UCLASS()
class ENCOUNTERFORGE_API UEnemyDefination : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:

	// UI

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	FText Name;



	// AI & Combat

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<class UBehaviorTree> BehaviorTree{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	float AttackRange{ 150.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	float DefendRange{ 400.f };





	// Attributes

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	float MaxHealth{ 100.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	float MaxStamina{ 100.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
	float MaxBlockArmor{ 100.f };




	// Character Movement Component

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Movement")
	float NormalSpeed{ 400.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Movement")
	float SprintSpeed{ 600.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Movement")
	bool bCanSprint{ false };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Movement")
	bool bUseControllerDesiredRotation{ false };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Movement")
	bool bOrientRotationToMovement{ true };







	// Animation

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> HitReactMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TObjectPtr<UAnimMontage> DeathMontage{};

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation")
	TMap<FName, UAnimMontage*> AttackMontages;

};
