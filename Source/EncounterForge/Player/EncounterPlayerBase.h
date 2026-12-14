// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterForge/Character/EncounterCharacterBase.h"
#include "PlayerDataTypes.h"
#include "EncounterPlayerBase.generated.h"

/**
 * 
 */

class UPlayerCombatComponent;

UCLASS()
class ENCOUNTERFORGE_API AEncounterPlayerBase : public AEncounterCharacterBase
{
	GENERATED_BODY()

public:

	AEncounterPlayerBase();

protected:

	// Called when the game starts or when spawned
	void BeginPlay() override;

	

public:

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class UCameraComponent> FollowCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<class USpringArmComponent> CameraBoom;


	UPROPERTY(BlueprintReadOnly, Category = "Status")
	EPlayerActionStates CurActionState = EPlayerActionStates::EPAS_Unoccupied;


	UFUNCTION(BlueprintPure)
	UPlayerCombatComponent* GetPlayerCombatCompo() const;
	
};
