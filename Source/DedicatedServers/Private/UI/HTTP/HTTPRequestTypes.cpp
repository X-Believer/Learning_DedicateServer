#include "UI/HTTP/HTTPRequestTypes.h"
#include "DedicatedServers/DedicatedServers.h"

namespace HTTPStatusMessages
{
	const FString BadRequest = TEXT("Bad Request");
}

void FDSMetaData::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("HTTP Request Metadata:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("HTTP Status Code: %d"), httpStatusCode);
	UE_LOG(LogDedicatedServers, Log, TEXT("Request ID: %s"), *requestId);
	UE_LOG(LogDedicatedServers, Log, TEXT("Attempts: %d"), attempts);
	UE_LOG(LogDedicatedServers, Log, TEXT("Total Retry Delay: %.2f"), totalRetryDelay);
}

void FDSListFleetsResponse::Dump() const
{
	for (const FString& FleetId : FleetIds)
	{
		UE_LOG(LogDedicatedServers, Log, TEXT("Fleet ID: %s"), *FleetId);
	}
	
	if (!NextToken.IsEmpty())
	{
		UE_LOG(LogDedicatedServers, Log, TEXT("Next Token: %s"), *NextToken);
	}
}

void FDSGameSession::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("Game Session Details:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("Creation Time: %s"), *CreationTime);
	UE_LOG(LogDedicatedServers, Log, TEXT("Creator ID: %s"), *CreatorId);
	UE_LOG(LogDedicatedServers, Log, TEXT("Current Player Session Count: %d"), CurrentPlayerSessionCount);
	UE_LOG(LogDedicatedServers, Log, TEXT("DNS Name: %s"), *DnsName);
	UE_LOG(LogDedicatedServers, Log, TEXT("Fleet ARN: %s"), *FleetArn);
	UE_LOG(LogDedicatedServers, Log, TEXT("Fleet ID: %s"), *FleetId);
	for (const auto& GameProperty : GameProperties)
	{
		UE_LOG(LogDedicatedServers, Log, TEXT("Game Property: %s = %s"), *GameProperty.Key, *GameProperty.Value);
	}
	UE_LOG(LogDedicatedServers, Log, TEXT("Game Session Data: %s"), *GameSessionData);
	UE_LOG(LogDedicatedServers, Log, TEXT("Game Session ID: %s"), *GameSessionId);
	UE_LOG(LogDedicatedServers, Log, TEXT("IP Address: %s"), *IpAddress);
	UE_LOG(LogDedicatedServers, Log, TEXT("Location: %s"), *Location);
	UE_LOG(LogDedicatedServers, Log, TEXT("Matchmaker Data: %s"), *MatchmakerData);
	UE_LOG(LogDedicatedServers, Log, TEXT("Maximum Player Session Count: %d"), MaximumPlayerSessionCount);
	UE_LOG(LogDedicatedServers, Log, TEXT("Name: %s"), *Name);
	UE_LOG(LogDedicatedServers, Log, TEXT("Player Session Creation Policy: %s"), *PlayerSessionCreationPolicy);
	UE_LOG(LogDedicatedServers, Log, TEXT("Port: %s"), *Port);
	UE_LOG(LogDedicatedServers, Log, TEXT("Status: %s"), *Status);
	UE_LOG(LogDedicatedServers, Log, TEXT("Status Reason: %s"), *StatusReason);
	UE_LOG(LogDedicatedServers, Log, TEXT("Termination Time: %s"), *TerminationTime);
}

void FDSPlayerSession::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("Player Session Details:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("Creation Time: %s"), *CreationTime);
	UE_LOG(LogDedicatedServers, Log, TEXT("Fleet ID: %s"), *FleetId);
	UE_LOG(LogDedicatedServers, Log, TEXT("Game Session ID: %s"), *GameSessionId);
	UE_LOG(LogDedicatedServers, Log, TEXT("IP Address: %s"), *IpAddress);
	UE_LOG(LogDedicatedServers, Log, TEXT("Player ID: %s"), *PlayerId);
	UE_LOG(LogDedicatedServers, Log, TEXT("Player Session ID: %s"), *PlayerSessionId);
	UE_LOG(LogDedicatedServers, Log, TEXT("Port: %d"), Port);
	UE_LOG(LogDedicatedServers, Log, TEXT("Status: %s"), *Status);
	UE_LOG(LogDedicatedServers, Log, TEXT("Termination Time: %s"), *TerminationTime);
}

void FDSCodeDeliveryDetails::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("CodeDeliveryDetails:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("  AttributeName: %s"), *AttributeName);
	UE_LOG(LogDedicatedServers, Log, TEXT("  DeliveryMedium: %s"), *DeliveryMedium);
	UE_LOG(LogDedicatedServers, Log, TEXT("  Destination: %s"), *Destination);
}

void FDSSignUpResponse::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("FDSSignUpResponse Details:"));
	CodeDeliveryDetails.Dump();
	UE_LOG(LogDedicatedServers, Log, TEXT("UserConfirmed: %s"), UserConfirmed ? TEXT("true") : TEXT("false"));
	UE_LOG(LogDedicatedServers, Log, TEXT("UserSub: %s"), *UserSub);
}

void FDSInitiateAuthResponse::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("FDSSignUpResponse Details:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("Email: %s"), *Email);
	AuthenticationResult.Dump();
}

void FDSRetrieveMatchStatsResponse::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("FDSRetrieveMatchStatsResponse:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("  highestStreak: %d"), highestStreak);
	UE_LOG(LogDedicatedServers, Log, TEXT("  dethroneElims: %d"), dethroneElims);
	UE_LOG(LogDedicatedServers, Log, TEXT("  gotFirstBlood: %d"), gotFirstBlood);
	UE_LOG(LogDedicatedServers, Log, TEXT("  defeats: %d"), defeats);
	UE_LOG(LogDedicatedServers, Log, TEXT("  scoredElims: %d"), scoredElims);
	UE_LOG(LogDedicatedServers, Log, TEXT("  email: %s"), *email);
	UE_LOG(LogDedicatedServers, Log, TEXT("  misses: %d"), misses);
	UE_LOG(LogDedicatedServers, Log, TEXT("  revengeElims: %d"), revengeElims);
	UE_LOG(LogDedicatedServers, Log, TEXT("  matchLosses: %d"), matchLosses);
	UE_LOG(LogDedicatedServers, Log, TEXT("  showstopperElims: %d"), showstopperElims);
	UE_LOG(LogDedicatedServers, Log, TEXT("  databaseId: %s"), *databaseId);
	UE_LOG(LogDedicatedServers, Log, TEXT("  headShotElims: %d"), headShotElims);
	UE_LOG(LogDedicatedServers, Log, TEXT("  username: %s"), *username);
	UE_LOG(LogDedicatedServers, Log, TEXT("  hits: %d"), hits);
	UE_LOG(LogDedicatedServers, Log, TEXT("  matchWins: %d"), matchWins);
}

void FDSNewDeviceMetadata::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("NewDeviceMetadata:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("  DeviceGroupKey: %s"), *DeviceGroupKey);
	UE_LOG(LogDedicatedServers, Log, TEXT("  DeviceKey: %s"), *DeviceKey);
}

void FDSAuthenticationResult::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("AuthenticationResult:"));
	UE_LOG(LogDedicatedServers, Log, TEXT("  AccessToken: %s"), *AccessToken);
	UE_LOG(LogDedicatedServers, Log, TEXT("  ExpiresIn: %d"), ExpiresIn);
	UE_LOG(LogDedicatedServers, Log, TEXT("  IdToken: %s"), *IdToken);
	UE_LOG(LogDedicatedServers, Log, TEXT("  RefreshToken: %s"), *RefreshToken);
	UE_LOG(LogDedicatedServers, Log, TEXT("  TokenType: %s"), *TokenType);
}

void FDSChallengeParameters::Dump() const
{
	UE_LOG(LogDedicatedServers, Log, TEXT("ChallengeParameters:"));
	for (const auto& Param : Parameters)
	{
		UE_LOG(LogDedicatedServers, Log, TEXT("  %s: %s"),
			*Param.Key, *Param.Value);
	}
}
