// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DodgeComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UDodgeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDodgeComponent();
	
	virtual void BeginPlay() override;
	
public: // Dodge Logic
	
	UPROPERTY(EditAnywhere, Category = "Dodge")
	TObjectPtr<UDataTable> DodgeTable;
	
	UPROPERTY(EditAnywhere, Category = "Dodge")
	TObjectPtr<class UAnimMontage> DodgeMontage;

	
	UFUNCTION()
	bool ExecuteDodge() const;
	
	float GetDodgeDirection() const;
	FName GetDogdeName(float Angle) const;
	
	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);
	
	
	
	
	
};
