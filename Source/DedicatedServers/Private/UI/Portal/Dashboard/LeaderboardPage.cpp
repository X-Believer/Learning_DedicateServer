// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/Dashboard/LeaderboardPage.h"
#include "UI/Portal/Dashboard/LeaderboardCard.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "UI/HTTP/HTTPRequestTypes.h"

void ULeaderboardPage::PopulateLeaderboard(TArray<FDSLeaderboardItem>& Leaderboard)
{
	ScrollBox_Leaderboard->ClearChildren();
	CalculateLeaderboardPlace(Leaderboard);
	for (const FDSLeaderboardItem& Item : Leaderboard)
	{
		if (ULeaderboardCard* Card = CreateWidget<ULeaderboardCard>(this, LeaderboardCardClass))
		{
			Card->SetPlayerInfo(Item.username, Item.matchWins, Item.place);
			ScrollBox_Leaderboard->AddChild(Card);
		}
	}
}

void ULeaderboardPage::CalculateLeaderboardPlace(TArray<FDSLeaderboardItem>& OutLeaderboard)
{
	OutLeaderboard.Sort([](const FDSLeaderboardItem& A, const FDSLeaderboardItem& B)
	{
		return A.matchWins > B.matchWins;
	});

	int32 CurrentRank = 1;
	for (int32 i = 0; i < OutLeaderboard.Num(); ++i)
	{
		if (i > 0 && OutLeaderboard[i].matchWins == OutLeaderboard[i - 1].matchWins)
		{
			OutLeaderboard[i].place = OutLeaderboard[i - 1].place; // Same rank for same score
		}
		else
		{
			OutLeaderboard[i].place = CurrentRank;
		}
		CurrentRank++;
	}
}

void ULeaderboardPage::SetStatusMessage(const FString& Message, bool bIsError)
{
	TextBlock_StatusMessage->SetText(FText::FromString(Message));
}
