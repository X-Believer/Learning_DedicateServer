// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Timers/TimerWidget.h"

#include "Components/TextBlock.h"
#include "Kismet/KismetStringLibrary.h"
#include "Player/DSPlayerController.h"

void UTimerWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	OwningPlayerController = Cast<ADSPlayerController>(GetOwningPlayer());
	if (IsValid(OwningPlayerController))
	{
		OwningPlayerController->OnTimerUpdated.AddDynamic(this, &UTimerWidget::OnTimerUpdated);
		OwningPlayerController->OnTimerStopped.AddDynamic(this, &UTimerWidget::OnTimerStopped);
	}
	
	if (bHiddenWhenInactive)
	{
		TextBlock_Time->SetRenderOpacity(0.0f);
	}
}

void UTimerWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if (bActive)
	{
		UpdateCountdown(InternalCountdown - InDeltaTime);
	}
}

void UTimerWidget::OnTimerUpdated(float TimeRemaining, ECountdownTimerType InTimerType)
{
	if (InTimerType != TimerType)
	{
		return;
	}	
	if (!bActive)
	{
		TimerStarted(TimeRemaining);
	}
	UpdateCountdown(TimeRemaining);
	K2_OnTimerUpdated(TimeRemaining, TimerType);
	
}

void UTimerWidget::OnTimerStopped(float TimeRemaining, ECountdownTimerType InTimerType)
{
	if (InTimerType != TimerType)
	{
		return;
	}
	TimerStopped();
	K2_OnTimerStopped(0.0f, TimerType);
}

FString UTimerWidget::FormatTime(float TimeSeconds) const
{
	TimeSeconds = bCanBeNegative ? TimeSeconds : FMath::Abs(TimeSeconds);
	FString DisplayTimeString;
	if (bShowCentiSeconds)
	{
		DisplayTimeString = UKismetStringLibrary::TimeSecondsToString(TimeSeconds);
	}
	else
	{
		const TCHAR* NegativeModifier = TimeSeconds < 0.f? TEXT("-") : TEXT("");
		TimeSeconds = FMath::Abs(TimeSeconds);
	
		const int32 NumMinutes = FMath::FloorToInt(TimeSeconds/60.f);
		const int32 NumSeconds = FMath::FloorToInt(TimeSeconds-(NumMinutes*60.f));

		DisplayTimeString = FString::Printf(TEXT("%s%02d:%02d"), NegativeModifier, NumMinutes, NumSeconds);
	}
	return DisplayTimeString;
}

void UTimerWidget::TimerStarted(float InitialTime)
{
	bActive = true;
	TextBlock_Time->SetRenderOpacity(1.0f);
	K2_OnTimerStarted(InitialTime, TimerType);
}

void UTimerWidget::TimerStopped()
{
	bActive = false;
	UpdateCountdown(0.0f);
	if (bHiddenWhenInactive)
	{
		TextBlock_Time->SetRenderOpacity(0.0f);
	}
}

void UTimerWidget::UpdateCountdown(float TimeSeconds)
{
	InternalCountdown = TimeSeconds;
	const FText TimerText = FText::FromString(FormatTime(InternalCountdown));
	TextBlock_Time->SetText(TimerText);
}