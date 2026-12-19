// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Career/ShooterCareerPage.h"
#include "UI/Portal/Dashboard/CareerAchievement.h"
#include "Components/ScrollBox.h"
#include "Player/MatchPlayerState.h"
#include "UI/HTTP/HTTPRequestTypes.h"

void UShooterCareerPage::OnRetrieveMatchStatsResponse(const FDSRetrieveMatchStatsResponse& Response)
{
	Super::OnRetrieveMatchStatsResponse(Response);
	
	ScrollBox_Achievements->ClearChildren();
	
	TMap<ESpecialElimType, int32> AchievementData;
	
	if (Response.defeats > 0) AchievementData.Add(ESpecialElimType::Defeats, Response.defeats);
	if (Response.scoredElims > 0) AchievementData.Add(ESpecialElimType::ScoredElims, Response.scoredElims);
	if (Response.misses > 0) AchievementData.Add(ESpecialElimType::Misses, Response.misses);
	if (Response.hits > 0) AchievementData.Add(ESpecialElimType::Hits, Response.hits);
	if (Response.highestStreak > 0) AchievementData.Add(ESpecialElimType::Streak, Response.highestStreak);
	if (Response.dethroneElims > 0) AchievementData.Add(ESpecialElimType::Dethrone, Response.dethroneElims);
	if (Response.gotFirstBlood > 0) AchievementData.Add(ESpecialElimType::FirstBlood, Response.gotFirstBlood);
	if (Response.revengeElims > 0) AchievementData.Add(ESpecialElimType::Revenge, Response.revengeElims);
	if (Response.showstopperElims > 0) AchievementData.Add(ESpecialElimType::Showstopper, Response.showstopperElims);
	if (Response.headShotElims > 0) AchievementData.Add(ESpecialElimType::Headshot, Response.headShotElims);
	
	check(SpecialElimData);
	
	for (const auto& Achievement : AchievementData)
	{
		const FString&  CareerAchievementName = SpecialElimData->SpecialElimInfo.FindChecked(Achievement.Key).CarrerPageAchievementName;
		UTexture2D* ElimIcon = SpecialElimData->SpecialElimInfo.FindChecked(Achievement.Key).ElimIcon;
		
		UCareerAchievement* AchievementWidget = CreateWidget<UCareerAchievement>(this, CareerAchievementWidgetClass);
		if (IsValid(AchievementWidget))
		{
			AchievementWidget->SetAchievementText(CareerAchievementName, Achievement.Value);
			if (ElimIcon)
			{
				AchievementWidget->SetAchievementIcon(ElimIcon);
			}
			ScrollBox_Achievements->AddChild(AchievementWidget);
		}
	}
	
}