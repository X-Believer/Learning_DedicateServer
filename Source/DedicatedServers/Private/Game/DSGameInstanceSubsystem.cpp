// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/DSGameInstanceSubsystem.h"
#include "DedicatedServers/DedicatedServers.h"

UDSGameInstanceSubsystem::UDSGameInstanceSubsystem()
{
	bIsGameLiftInitialized = false;
}

void UDSGameInstanceSubsystem::InitGameLift(const FServerParameters& ServerParameters)
{
	if (bIsGameLiftInitialized) return;
	
#if WITH_GAMELIFT
	UE_LOG(LogDedicatedServers, Log, TEXT("Initializing GameLift"));
	FGameLiftServerSDKModule* GameLiftSdkModule = &FModuleManager::LoadModuleChecked<FGameLiftServerSDKModule>(FName("GameLiftServerSDK"));
	
	GameLiftSdkModule->InitSDK(ServerParameters);
	
	auto OnGameSession = [GameLiftSdkModule](Aws::GameLift::Server::Model::GameSession InGameSession)
	{
		FString GameSessionId = FString(InGameSession.GetGameSessionId());
		UE_LOG(LogDedicatedServers, Log, TEXT("GameSession Initializing: %s"), *GameSessionId);
		GameLiftSdkModule->ActivateGameSession();
	};
	ProcessParameters.OnStartGameSession.BindLambda(OnGameSession);
	
	auto OnProcessTerminate = [GameLiftSdkModule]()
	{
		UE_LOG(LogDedicatedServers, Log, TEXT("Process Terminate"));
		GameLiftSdkModule->ProcessEnding();
	};
	ProcessParameters.OnTerminate.BindLambda(OnProcessTerminate);
	
	auto OnHealthCheck = []() -> bool
	{
		UE_LOG(LogDedicatedServers, Log, TEXT("Health Check"));
		return true;
	};
	ProcessParameters.OnHealthCheck.BindLambda(OnHealthCheck);
	
	int32 Port = FURL::UrlConfig.DefaultPort;
	ParseCommandLinePort(Port);
	ProcessParameters.port = Port;
	
	TArray<FString> LogFiles;
	LogFiles.Add(TEXT("FPSTemplate/Saved/Logs/FPSTemplate.log"));
	ProcessParameters.logParameters = LogFiles;
	
	UE_LOG(LogDedicatedServers, Log, TEXT("Calling Process Ready."));
	GameLiftSdkModule->ProcessReady(ProcessParameters);

	
#endif

	bIsGameLiftInitialized = true;
}

void UDSGameInstanceSubsystem::ParseCommandLinePort(int32& OutPort)
{
	TArray<FString> CommandLineSwitches;
	TArray<FString> CommandLineTokens;
	FCommandLine::Parse(FCommandLine::Get(), CommandLineTokens, CommandLineSwitches);
	for (const FString& Switch : CommandLineSwitches)
	{
		FString Key, Value;
		if (Switch.Split(TEXT("="), &Key, &Value))
		{
			if (Key.Equals(TEXT("port"), ESearchCase::IgnoreCase) && Value.IsNumeric())
			{
				LexFromString(OutPort, *Value);
				return;
			}
		}
	}
}
