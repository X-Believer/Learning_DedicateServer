// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/Dashboard/DashboardOverlay.h"

#include "Components/Button.h"
#include "Components/WidgetSwitcher.h"
#include "UI/GameStats/GameStatsManager.h"
#include "UI/Portal/Dashboard/CareerPage.h"
#include "UI/Portal/Dashboard/GamePage.h"
#include "UI/Portal/Dashboard/LeaderboardPage.h"

void UDashboardOverlay::NativeConstruct()
{
	Super::NativeConstruct();
	
	GameStatsManager = NewObject<UGameStatsManager>(this, GameStatsManagerClass);
	EnableAllButtons();
	GameStatsManager->OnRetrieveMatchStatsResponseReceived.AddDynamic(CareerPage, &UCareerPage::OnRetrieveMatchStatsResponse);
	GameStatsManager->RetrieveMatchStatsStatusMessage.AddDynamic(CareerPage, &UCareerPage::SetStatusMessage);
	GameStatsManager->OnRetrieveLeaderboard.AddDynamic(LeaderboardPage, &ULeaderboardPage::PopulateLeaderboard);
	GameStatsManager->RetrieveLeaderboardStatusMessage.AddDynamic(LeaderboardPage, &ULeaderboardPage::SetStatusMessage);
	
	GameButton->OnClicked.AddDynamic(this, &UDashboardOverlay::ShowGamePage);
	CareerButton->OnClicked.AddDynamic(this, &UDashboardOverlay::ShowCareerPage);
	LeaderboardButton->OnClicked.AddDynamic(this, &UDashboardOverlay::ShowLeaderboardPage);
	
	ShowGamePage();
}

void UDashboardOverlay::ShowGamePage()
{
	EnableAllButtons();
	GameButton->SetIsEnabled(false);
	WidgetSwitcher->SetActiveWidget(GamePage);
}

void UDashboardOverlay::ShowCareerPage()
{
	EnableAllButtons();
	CareerButton->SetIsEnabled(false);
	WidgetSwitcher->SetActiveWidget(CareerPage);
	GameStatsManager->RetrieveMatchStats();
}

void UDashboardOverlay::ShowLeaderboardPage()
{
	EnableAllButtons();
	LeaderboardButton->SetIsEnabled(false);
	WidgetSwitcher->SetActiveWidget(LeaderboardPage);
	GameStatsManager->RetrieveLeaderboard();
}

void UDashboardOverlay::EnableAllButtons()
{
	GameButton->SetIsEnabled(true);
	CareerButton->SetIsEnabled(true);
	LeaderboardButton->SetIsEnabled(true);
}
