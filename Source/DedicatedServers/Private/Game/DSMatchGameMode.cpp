// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/DSMatchGameMode.h"

#include "Player/DSPlayerController.h"

ADSMatchGameMode::ADSMatchGameMode()
{
	bUseSeamlessTravel = true;
	MatchStatus = EMatchStatus::WaitingForPlayers;
	PreMatchTimer.Type = ECountdownTimerType::PreMatchCountdown;
	MatchTimer.Type = ECountdownTimerType::InMatchCountdown;
	PostMatchTimer.Type = ECountdownTimerType::PostMatchCountdown;
}

void ADSMatchGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	
	if (MatchStatus == EMatchStatus::WaitingForPlayers)
	{
		MatchStatus = EMatchStatus::PreMatch;
		StartCountdownTimer(PreMatchTimer);
	}
}

void ADSMatchGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);
	RemovePlayerSession(Exiting);
}

void ADSMatchGameMode::InitSeamlessTravelPlayer(AController* NewController)
{
	Super::InitSeamlessTravelPlayer(NewController);
	if (MatchStatus == EMatchStatus::WaitingForPlayers)
	{
		MatchStatus = EMatchStatus::PreMatch;
		StartCountdownTimer(PreMatchTimer);
	}
}

void ADSMatchGameMode::OnCountdownTimerFinished(ECountdownTimerType Type)
{
	Super::OnCountdownTimerFinished(Type);
	
	if (Type == ECountdownTimerType::PreMatchCountdown)
	{
		StopCountdownTimer(PreMatchTimer);
		MatchStatus = EMatchStatus::InMatch;
		StartCountdownTimer(MatchTimer);
		SetClientInputEnabled(true);
	}
	else if (Type == ECountdownTimerType::InMatchCountdown)
	{
		StopCountdownTimer(MatchTimer);
		MatchStatus = EMatchStatus::PostMatch;
		StartCountdownTimer(PostMatchTimer);
		SetClientInputEnabled(false);
	}
	else if (Type == ECountdownTimerType::PostMatchCountdown)
	{
		StopCountdownTimer(PostMatchTimer);
		MatchStatus = EMatchStatus::SeamlessTravel;
		TrySeamlessTravel(LobbyMap);
	}
}

void ADSMatchGameMode::SetClientInputEnabled(bool bEnabled)
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PlayerController = It->Get();
		if (ADSPlayerController* DSPlayerController = Cast<ADSPlayerController>(PlayerController))
		{
			DSPlayerController->ClientSetInputEnabled(bEnabled);
		}
	}
}
