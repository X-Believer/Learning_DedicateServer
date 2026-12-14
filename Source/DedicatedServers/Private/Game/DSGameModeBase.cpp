// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/DSGameModeBase.h"

#include "aws/gamelift/server/GameLiftServerAPI.h"
#include "Kismet/GameplayStatics.h"
#include "Player/DSPlayerController.h"

void ADSGameModeBase::StartCountdownTimer(FCountdownTimerHandle& CountdownTimerHandle)
{
	CountdownTimerHandle.TimerFinishedDelegate.BindWeakLambda(this, [&]()
	{
		OnCountdownTimerFinished(CountdownTimerHandle.Type);
	});
	
	GetWorldTimerManager().SetTimer(
		CountdownTimerHandle.TimerFinishedHandle, 
		CountdownTimerHandle.TimerFinishedDelegate, 
		CountdownTimerHandle.CountdownTime, 
		false);
	
	CountdownTimerHandle.TimerUpdateDelegate.BindWeakLambda(this, [&]()
	{
		UpdateCountdownTimer(CountdownTimerHandle);
	});
	
	GetWorldTimerManager().SetTimer(
		CountdownTimerHandle.TimerUpdateHandle, 
		CountdownTimerHandle.TimerUpdateDelegate, 
		CountdownTimerHandle.CountdownUpdateInterval, 
		true);
}

void ADSGameModeBase::StopCountdownTimer(FCountdownTimerHandle& CountdownTimerHandle)
{
	CountdownTimerHandle.State = ECountdownTimerState::Stopped;
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle.TimerFinishedHandle);
	GetWorldTimerManager().ClearTimer(CountdownTimerHandle.TimerUpdateHandle);
	if (CountdownTimerHandle.TimerFinishedDelegate.IsBound())
	{
		CountdownTimerHandle.TimerFinishedDelegate.Unbind();
	}
	if (CountdownTimerHandle.TimerUpdateDelegate.IsBound())
	{
		CountdownTimerHandle.TimerUpdateDelegate.Unbind();
	}
	
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		ADSPlayerController* DSPlayerController = Cast<ADSPlayerController>(It->Get());
		if (IsValid(DSPlayerController))
		{
			DSPlayerController->Client_TimerStopped(0.f, CountdownTimerHandle.Type);
		}
	}
}

void ADSGameModeBase::UpdateCountdownTimer(const FCountdownTimerHandle& CountdownTimerHandle)
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		ADSPlayerController* DSPlayerController = Cast<ADSPlayerController>(It->Get());
		if (IsValid(DSPlayerController))
		{
			const float TimeRemaining = CountdownTimerHandle.CountdownTime - GetWorldTimerManager().GetTimerElapsed(CountdownTimerHandle.TimerFinishedHandle);
			DSPlayerController->Client_TimerUpdated(TimeRemaining, CountdownTimerHandle.Type);
		}
	}
}

void ADSGameModeBase::OnCountdownTimerFinished(ECountdownTimerType Type)
{
}

void ADSGameModeBase::TrySeamlessTravel(TSoftObjectPtr<UWorld> DestinationMap)
{
	const FString MapName = DestinationMap.ToSoftObjectPath().GetAssetName();
    if (GIsEditor)
    {
    	UGameplayStatics::OpenLevelBySoftObjectPtr(this, DestinationMap);
    }
    else
    {
    	GetWorld()->ServerTravel(MapName);
    }
}

void ADSGameModeBase::RemovePlayerSession(AController* Exiting)
{
	ADSPlayerController* ExitingPlayerController = Cast<ADSPlayerController>(Exiting);
	if (!ExitingPlayerController) return;
	
#if WITH_GAMELIFT
	const FString PlayerSessionId = ExitingPlayerController->PlayerSessionId;
	if (!PlayerSessionId.IsEmpty())
	{
		Aws::GameLift::Server::RemovePlayerSession(TCHAR_TO_ANSI(*PlayerSessionId));
	}
#endif
}
