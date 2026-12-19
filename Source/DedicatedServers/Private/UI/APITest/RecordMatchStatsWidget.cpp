// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/APITest/RecordMatchStatsWidget.h"

#include "Components/Button.h"
#include "Player/DSLocalPlayerSubsystem.h"
#include "UI/GameStats/GameStatsManager.h"
#include "UI/HTTP/HTTPRequestTypes.h"

void URecordMatchStatsWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	GameStatsManager = NewObject<UGameStatsManager>(this, GameStatsManagerClass);
	Button_RecordMatchStats->OnClicked.AddDynamic(this, &URecordMatchStatsWidget::RecordMatchStatsButtonClicked);
	
}

void URecordMatchStatsWidget::RecordMatchStatsButtonClicked()
{
	check(GameStatsManager);

	const FString Username = "TestUser";
	FDSRecordMatchStatsInput RecordMatchStatsInput;
	RecordMatchStatsInput.username = Username;
	RecordMatchStatsInput.matchStats.scoredElims = 10;
	RecordMatchStatsInput.matchStats.defeats = 5;
	
	GameStatsManager->RecordMatchStats(RecordMatchStatsInput);
}
