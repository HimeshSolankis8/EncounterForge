// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EncounterCharacterBase.h"
#include "EncounterForge/Interfaces/ISmartEnemyAI.h"
#include "EncounterEnemyBase.generated.h"

/**
 * 
 */
UCLASS()
class ENCOUNTERFORGE_API AEncounterEnemyBase : public AEncounterCharacterBase, public IISmartEnemyAI
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEncounterEnemyBase();
	
protected:

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
public:

	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<class USmartEnemyAiDefaultsPD> EnemyDefaults;
	



// =============================================================================================================
// -----------------Interface Implementations-----------------
// =============================================================================================================

public: 

	/**
	* Smart Enemy AI Interface
	*/



	


	
};
