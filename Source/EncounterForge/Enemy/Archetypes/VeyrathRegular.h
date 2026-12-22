// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Enemy/EncounterEnemyBase.h"
#include "VeyrathRegular.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EVeyrathAttack : uint8
{
	EVA_Kick   UMETA(DisplayName = "Kick"),
	EVA_Combo  UMETA(DisplayName = "Combo"),
	EVA_Heavy UMETA(DisplayName = "Heavy"),
	EVA_GapCloser UMETA(DisplayName = "GapCloser"),

	EVA_MAX    UMETA(Hidden)
};

UCLASS()
class ENCOUNTERFORGE_API AVeyrathRegular : public AEncounterEnemyBase
{
	GENERATED_BODY()

public:
	AVeyrathRegular();


protected:

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<class UWidgetComponent> HealthBarComponent;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<class UHealthWidget> HealthBarWidgetClass;

	UPROPERTY()
	TObjectPtr<UHealthWidget> HealthBar;


	class UAnimInstance* GetEnemyAnimInstance();



public:

	void KickAttack();
	void ComboAttack();
	void HeavyAttack();
	void GapCloserAttack();


	virtual void HandleOnHealthChanged(float Percentage) override;


	
};
