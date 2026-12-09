// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "PlayerHealthWidget.generated.h"

/**
 * 
 */
UCLASS()
class AIPROJECT_API UPlayerHealthWidget : public UUserWidget
{
	GENERATED_BODY()





public:
	UFUNCTION(BlueprintCallable , Category="Health")
	void UpdateHealth(float HealthPercentage);

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthProgressBar;

private:
	float CurrentPercent = 1.0f;
	float TargetPercent = 1.0f;

	float InterSpeed = 3.0f;

	
};
