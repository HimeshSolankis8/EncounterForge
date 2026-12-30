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
// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBlocking, bool, bCanBeParried, AActor*, DamageCauser);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBlockingEnd);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPoiseCracked);


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UBlockComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void OnNotifyBegin(FName NotifyName, const FBranchingPointNotifyPayload& Payload);
	
private:
	
	class AEncounterCharacterBase* Chr;
	UAnimInstance* AnimInstance;
	
	float Poise = 100.f;
	

	bool bIsBlocking = false;
	
public:
	
	bool CanBlockAttack(bool bIsAttackBlockable) const;
	
	void HandleBlockedAttack(bool bCanParry, AActor* DamageCauser, float DamageAmount);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	float MaxPoise = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blocking")
	TObjectPtr<UAnimMontage> StartBlockMontage;
	
	UFUNCTION(BlueprintPure)
	FORCEINLINE float GetPoise() const { return Poise / MaxPoise; }
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Blocking")
	TObjectPtr<UAnimMontage> EndBlockMontage;
	
	UFUNCTION(BlueprintCallable)
	FORCEINLINE void SetBlocking(bool bShouldBlocking) { bIsBlocking = bShouldBlocking; }
	
	UFUNCTION(BlueprintCallable)
	float DecreasePoise(float Amount);

	UFUNCTION(BlueprintCallable)
	float IncreasePoise(float Amount);
	
public: // Blocking Logic
	
	EBlockingState CurrentBlockingState = EBlockingState::EBS_NotBlocking;
	
	UPROPERTY(BlueprintAssignable)
	FOnBlocking OnBlocking;
	
	UPROPERTY(BlueprintAssignable)
	FOnBlockingEnd BlockingEnd;

	UPROPERTY(BlueprintAssignable)
	FOnPoiseCracked OnPoiseCracked;
	
	UFUNCTION()	
	void HandleBlockStart();

	UFUNCTION()
	void HandleBlockEnd();
	
	
	
	
	
};
