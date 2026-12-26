// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BlockComponent.generated.h"

/*********************************************/
// classes
class UAnimMontage;

/*********************************************/

UENUM(BlueprintType)
enum class EBlockingState : uint8
{
	EBS_NotBlocking   UMETA(DisplayName = "NotBlocking"),
	EBS_TryToBlock   UMETA(DisplayName = "TryToBlock"),
	EBS_EndBlock   UMETA(DisplayName = "EndBlock"),
	EBS_BlockingLoop   UMETA(DisplayName = "BlockingLoop"),

	EBS_MAX UMETA(Hidden)
};

/*********************************************/

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBlockingEnd);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UBlockComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UBlockComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);
	
private:
	
	class AEncounterCharacterBase* Chr;
	class UAnimInstance* AnimInstance;
	
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blocking")
	TObjectPtr<UAnimMontage> StartBlockMontage;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blocking")
	TObjectPtr<UAnimMontage> EndBlockMontage;
	
	
	
public: // Blocking Logic
	
	EBlockingState CurrentBlockingState = EBlockingState::EBS_NotBlocking;
	
	UPROPERTY(BlueprintAssignable)
	FOnBlockingEnd BlockingEnd;
	
	UFUNCTION()	
	void HandleBlockStart();

	UFUNCTION()
	void HandleBlockEnd();
	
	
	void SetBlockingMontages(UAnimMontage* Start, UAnimMontage* End);
	
	
	
	
	
	
};
