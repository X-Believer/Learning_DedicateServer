// Fill out your copyright notice in the Description page of Project Settings.


#include "Lobby/LobbyState.h"

#include "Net/UnrealNetwork.h"


ALobbyState::ALobbyState()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	bAlwaysRelevant = true;
}

void ALobbyState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ALobbyState, PlayerInfoArray);
}

void ALobbyState::AddPlayerInfo(const FLobbyPlayerInfo& PlayerInfo)
{
	PlayerInfoArray.AddPlayer(PlayerInfo);
}

void ALobbyState::RemovePlayerInfo(const FString& Username)
{
	PlayerInfoArray.RemovePlayer(Username);
}

TArray<FLobbyPlayerInfo> ALobbyState::GetPlayerInfoArray() const
{
	return PlayerInfoArray.Players;
}

void ALobbyState::OnRep_PlayerInfoArray()
{
	FLobbyPlayerInfoDelta Delta = ComputePlayerInfoDelta(LastPlayerInfoArray.Players, PlayerInfoArray.Players);
	for (const FLobbyPlayerInfo& AddedPlayer : Delta.AddedPlayers)
	{
		OnPlayerInfoAdded.Broadcast(AddedPlayer);
	}
	for (const FLobbyPlayerInfo& RemovedPlayer : Delta.RemovedPlayers)
	{
		OnPlayerInfoRemoved.Broadcast(RemovedPlayer);
	}
	
	LastPlayerInfoArray = PlayerInfoArray;
}

FLobbyPlayerInfoDelta ALobbyState::ComputePlayerInfoDelta(const TArray<FLobbyPlayerInfo>& OldArray, const TArray<FLobbyPlayerInfo>& NewArray) const
{
	FLobbyPlayerInfoDelta Delta;
	
	TMap<FString, const FLobbyPlayerInfo*> OldMap;
	TMap<FString, const FLobbyPlayerInfo*> NewMap;

	for (const FLobbyPlayerInfo& Player : OldArray)
	{
		OldMap.Add(Player.Username, &Player);
	}

	for (const FLobbyPlayerInfo& Player : NewArray)
	{
		NewMap.Add(Player.Username, &Player);
	}

	for (const auto& OldPlayerInfo : OldArray)
	{
		if (!NewMap.Contains(OldPlayerInfo.Username))
		{
			Delta.RemovedPlayers.Add(OldPlayerInfo);
		}
	}
	for (const auto& NewPlayerInfo : NewArray)
	{
		if (!OldMap.Contains(NewPlayerInfo.Username))
		{
			Delta.AddedPlayers.Add(NewPlayerInfo);
		}
	}

	return Delta;
}

