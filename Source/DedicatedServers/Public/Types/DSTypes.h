#pragma once

#include "DSTypes.generated.h"

UENUM(BlueprintType)
enum class ECountdownTimerState : uint8
{
	NotStarted UMETA(DisplayName = "Not Started"),
	Started UMETA(DisplayName = "Started"),
	Paused UMETA(DisplayName = "Paused"),
	Stopped UMETA(DisplayName = "Stopped"),
};

UENUM(BlueprintType)
enum class ECountdownTimerType : uint8
{
	LobbyCountdown UMETA(DisplayName = "Lobby Countdown"),
	PreMatchCountdown UMETA(DisplayName = "Pre Match Countdown"),
	InMatchCountdown UMETA(DisplayName = "In Match Countdown"),
	PostMatchCountdown UMETA(DisplayName = "Post Match Countdown"),
	None UMETA(DisplayName = "None"),
};

UENUM()
enum class EMatchStatus : uint8
{
	WaitingForPlayers UMETA(DisplayName = "Waiting For Players"),
	PreMatch UMETA(DisplayName = "Pre Match Countdown"),
	InMatch UMETA(DisplayName = "In Match"),
	PostMatch UMETA(DisplayName = "Post Match Countdown"),
	SeamlessTravel UMETA(DisplayName = "Seamless Travel"),
};

UENUM()
enum class ELobbyStatus : uint8
{
	WaitingForPlayers UMETA(DisplayName = "Waiting For Players"),
	CountdownToTravel UMETA(DisplayName = "Countdown To Travel"),
	SeamlessTravel UMETA(DisplayName = "Seamless Travel")
};

USTRUCT(BlueprintType)
struct FCountdownTimerHandle
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	ECountdownTimerState State = ECountdownTimerState::NotStarted;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	ECountdownTimerType Type = ECountdownTimerType::None;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float CountdownTime = 0.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float CountdownUpdateInterval = 1.0f;
	
	FTimerHandle TimerFinishedHandle {};
	FTimerHandle TimerUpdateHandle {};
	FTimerDelegate TimerFinishedDelegate {};
	FTimerDelegate TimerUpdateDelegate {};
};

inline bool operator==(const FCountdownTimerHandle& lhs, const FCountdownTimerHandle& rhs)
{
	return lhs.Type == rhs.Type;
}
