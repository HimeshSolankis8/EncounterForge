// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HitDetectionComponent.generated.h"

// Delegates
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FStartHitDetectionTick);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHitDetectionComplete, bool, bWasSuccess, TArray<FHitResult>&, HitResults);


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ENCOUNTERFORGE_API UHitDetectionComponent : public UActorComponent
{
	GENERATED_BODY()

public: // Variables
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "A_Hit_Detection")
	float HitTraceRadius = 20.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "A_Hit_Detection")
	bool bEnableSecond_HitDetection = false;
	
	UPROPERTY(BlueprintCallable, BlueprintAssignable, Category = "A_Hit_Detection")
	FStartHitDetectionTick StartHitDetectionTick;
	
	UPROPERTY(BlueprintCallable, BlueprintAssignable, Category = "A_Hit_Detection")
	FOnHitDetectionComplete HitDetectionComplete;

	
protected:
	
	// Timer for Hit traces for Melee Attacks, also  consider double Melee.
	FTimerHandle Primary_HitDetection_TimerHandle;
	FTimerHandle Secondary_HitDetection_TimerHandle;
	
	UFUNCTION()
	void OnHitDetectionBegin();
	
	void PrimaryHitDetectionTick();
	void SecondaryHitDetectionTick();
	
public: // Functions
	
	UFUNCTION(BlueprintCallable, Category = "A_Hit_Detection")
	bool InitHitDetection();
	
	UFUNCTION(BlueprintCallable, Category = "A_Hit_Detection")
	void OnHitDetectionEnd();

protected: // Effects

	void PlayHitEffects(FVector ImpactPoint) const;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "B_Effects")
	TObjectPtr<USoundBase> HitImpactSound;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "B_Effects")
	TObjectPtr<UParticleSystem> HitImpactParticle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "B_Effects")
	TObjectPtr<class UNiagaraSystem> HitImpactNiagara;

	
private:
	
	const float HitDetectionTickRate = 1.f / 30.f;
	
	TArray<AActor*> HitDetectedActors;
	
	void PerformHitDetection(FVector Start, FVector End) const;
	
};
