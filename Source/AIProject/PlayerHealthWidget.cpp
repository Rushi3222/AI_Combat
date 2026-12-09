// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerHealthWidget.h"

#include "Math/UnrealMathUtility.h"

void UPlayerHealthWidget::UpdateHealth(float HealthPercentage)
{

	TargetPercent = FMath::Clamp(HealthPercentage, 0.0f, 1.0f);

	UE_LOG(LogTemp, Warning,
		TEXT("Widget received health: %f"), TargetPercent);
}

void UPlayerHealthWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	CurrentPercent = FMath::FInterpTo(CurrentPercent, TargetPercent, InDeltaTime, InterSpeed);

	if (HealthProgressBar)
	{
		HealthProgressBar->SetPercent(CurrentPercent);
	}
}
