// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DSGameModeBase.h"
#include "GameLiftServerSDK.h"
#include "DSLobbyGameMode.generated.h"

class UDSGameInstanceSubsystem;
/**
 * 
 */
UCLASS()
class DEDICATEDSERVERS_API ADSLobbyGameMode : public ADSGameModeBase
{
	GENERATED_BODY()
	
public:
	ADSLobbyGameMode();
	void CheckAndStartLobbyCountdown();
	virtual void PostLogin(APlayerController* NewPlayer) override;
	
protected:
	virtual void BeginPlay() override;
	virtual void OnCountdownTimerFinished(ECountdownTimerType Type) override;
	virtual void InitSeamlessTravelPlayer(AController* NewController) override;
	void CheckAndStopLobbyCountdown();
	virtual void Logout(AController* Exiting) override;
	
	
	UPROPERTY()
	ELobbyStatus LobbyStatus;
	UPROPERTY(EditDefaultsOnly)
	int32 MinPlayers;
	
	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UWorld> DestinationMap;
	
private:
	UPROPERTY()
	TObjectPtr<UDSGameInstanceSubsystem> DSGameInstanceSubsystem;
	
	UPROPERTY(EditDefaultsOnly)
	FCountdownTimerHandle LobbyCountdownTimer;
	
	void InitGameLift();
	void SetServerParameters(FServerParameters& ServerParameters);
	
};
