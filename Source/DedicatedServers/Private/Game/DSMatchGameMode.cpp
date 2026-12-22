// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/DSMatchGameMode.h"

#include "Player/DSPlayerController.h"
#include "Player/DS_MatchPlayerState.h"
#include "UI/GameStats/GameStatsManager.h"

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

void ADSMatchGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	GameStatsManager = NewObject<UGameStatsManager>(this, GameStatsManagerClass);
	GameStatsManager->OnUpdateLeaderboardSucceeded.AddDynamic(this, &ADSMatchGameMode::OnLeaderboardUpdated);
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
		OnMatchEnded();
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

void ADSMatchGameMode::EndMatchForPlayerStates()
{
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (ADSPlayerController* DSPlayerController = Cast<ADSPlayerController>(It->Get()); IsValid(DSPlayerController))
		{
			if (ADS_MatchPlayerState* MatchPlayerState = DSPlayerController->GetPlayerState<ADS_MatchPlayerState>(); IsValid(MatchPlayerState))
			{
				MatchPlayerState->OnMatchEnded(DSPlayerController->Username);
			}
		}
	}
}

void ADSMatchGameMode::OnMatchEnded()
{
	
}

void ADSMatchGameMode::OnLeaderboardUpdated()
{
	EndMatchForPlayerStates();
}

void ADSMatchGameMode::UpdateLeaderboard(const TArray<FString>& LeaderIds)
{
	if (IsValid(GameStatsManager))
	{
		GameStatsManager->UpdateLeaderboard(LeaderIds);
	}
}
