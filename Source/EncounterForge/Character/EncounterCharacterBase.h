// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EncounterCharacterBase.generated.h"

UCLASS()
class ENCOUNTERFORGE_API AEncounterCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEncounterCharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

<<<<<<< HEAD
=======
public:

	/**
	* COMPONENTS
	*/
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UAttackComponent* AttackComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	class UDamageableComponent* DamageableComponent;

>>>>>>> 8292a6f (Added an Components to EncounterCharacterBaseAdd Unreal project)
};
