// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthWidget.generated.h"





UCLASS()
class ENCOUNTERFORGE_API UHealthWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<class UProgressBar> HealthBar;

public:

	UFUNCTION(BlueprintCallable)
	void SetHealthChanged(float Percent);


};
