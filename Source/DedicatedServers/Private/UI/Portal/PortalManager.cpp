// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/PortalManager.h"

#include "HttpModule.h"
#include "JsonObjectConverter.h"
#include "Data/API/APIData.h"
#include "GameplayTags/DedicatedServersTags.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Kismet/GameplayStatics.h"
#include "Player/DSLocalPlayerSubsystem.h"
#include "UI/HTTP/HTTPRequestTypes.h"
#include "UI/Interfaces/HUDManagement.h"
#include "GameFramework/HUD.h"


void UPortalManager::SignIn(const FString& Username, const FString& Password)
{
	check(APIData);
	SignInStatusMessageDelegate.Broadcast(TEXT("Signing in..."), false);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	if (!Request->OnProcessRequestComplete().IsBoundToObject(this))
	{
		Request->OnProcessRequestComplete().BindUObject(this, &ThisClass::SignIn_Response);
	}
	const FString APIUrl = APIData->GetAPIEndPoint(DedicatedServersTags::PortalAPI::SignIn);
	Request->SetURL(APIUrl);
	Request->SetVerb(TEXT("POST"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	
	LastUsername = Username;
	TMap<FString, FString> Params = {
		{ TEXT("username"), Username },
		{ TEXT("password"), Password }
	};
	const FString SerializedContent = SerializeJsonContent(Params);
	
	Request->SetContentAsString(SerializedContent);
	Request->ProcessRequest();
}

void UPortalManager::SignIn_Response(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
	if (!bWasSuccessful)
	{
		SignInStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
		return;
	}
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
	if (FJsonSerializer::Deserialize(JsonReader, JsonObject))
	{
		if (ContainsError(JsonObject))
		{
			SignInStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
			return;
		}
		
		FDSInitiateAuthResponse InitiateAuthResponse;
		FJsonObjectConverter::JsonObjectToUStruct(JsonObject.ToSharedRef(), &InitiateAuthResponse);
		InitiateAuthResponse.Dump();
		
		APlayerController* LocalPlayerController = GEngine->GetFirstLocalPlayerController(GetWorld());
		if (IsValid(LocalPlayerController))
		{
			ULocalPlayer* LocalPlayer = LocalPlayerController->GetLocalPlayer();
			if (IsValid(LocalPlayer))
			{
				UDSLocalPlayerSubsystem* LocalPlayerSubsystem = GetLocalPlayerSubsystem();
				if (IsValid(LocalPlayerSubsystem))
				{
					LocalPlayerSubsystem->InitializeTokens(InitiateAuthResponse.AuthenticationResult, this);
					LocalPlayerSubsystem->Username = LastUsername;
					LocalPlayerSubsystem->Email = InitiateAuthResponse.Email;
				}
				
				if (IHUDManagement* HUDManagement = Cast<IHUDManagement>(LocalPlayerController->GetHUD()))
				{
					HUDManagement->OnSignIn();
				}
			}
		}
	}
	else
	{
		SignInStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
	}
}

void UPortalManager::SignUp(const FString& Username, const FString& Password, const FString& Email)
{
	check(APIData);
	SignUpStatusMessageDelegate.Broadcast(TEXT("Signing up..."), false);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	if (!Request->OnProcessRequestComplete().IsBoundToObject(this))
	{
		Request->OnProcessRequestComplete().BindUObject(this, &ThisClass::SignUp_Response);
	}
	const FString APIUrl = APIData->GetAPIEndPoint(DedicatedServersTags::PortalAPI::SignUp);
	Request->SetURL(APIUrl);
	Request->SetVerb(TEXT("POST"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	
	LastUsername = Username;
	TMap<FString, FString> Params = {
		{ TEXT("username"), Username },
		{ TEXT("password"), Password },
		{ TEXT("email"), Email }
	};
	const FString SerializedContent = SerializeJsonContent(Params);
	
	Request->SetContentAsString(SerializedContent);
	Request->ProcessRequest();
}

void UPortalManager::SignUp_Response(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
	if (!bWasSuccessful)
	{
		SignUpStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
		return;
	}
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
	if (FJsonSerializer::Deserialize(JsonReader, JsonObject))
	{
		if (ContainsError(JsonObject))
		{
			SignUpStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
			return;
		}
		
		FJsonObjectConverter::JsonObjectToUStruct(JsonObject.ToSharedRef(), &LastSignUpResponse);
		OnSignUpSucceeded.Broadcast();
	}
	else
	{
		SignUpStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
	}
}

void UPortalManager::ConfirmSignUp(const FString& ConfirmationCode)
{
	check(APIData);
	ConfirmSignUpStatusMessageDelegate.Broadcast(TEXT("Confirming sign up..."), false);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	if (!Request->OnProcessRequestComplete().IsBoundToObject(this))
	{
		Request->OnProcessRequestComplete().BindUObject(this, &ThisClass::Confirm_Response);
	}
	const FString APIUrl = APIData->GetAPIEndPoint(DedicatedServersTags::PortalAPI::ConfirmSignUp);
	Request->SetURL(APIUrl);
	Request->SetVerb(TEXT("PUT"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	
	TMap<FString, FString> Params = {
		{ TEXT("username"), LastUsername },
		{ TEXT("confirmationCode"), ConfirmationCode },
	};
	const FString SerializedContent = SerializeJsonContent(Params);
	
	Request->SetContentAsString(SerializedContent);
	Request->ProcessRequest();
}

void UPortalManager::Confirm_Response(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
	if (!bWasSuccessful)
	{
		ConfirmSignUpStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
		return;
	}
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
	if (FJsonSerializer::Deserialize(JsonReader, JsonObject))
	{
		if (ContainsError(JsonObject))
		{
			if (JsonObject->HasField(TEXT("name")))
			{
				FString ErrorMessage = JsonObject->GetStringField(TEXT("name"));
				if (ErrorMessage.Equals(TEXT("CodeMismatchException"), ESearchCase::IgnoreCase))
				{
					ConfirmSignUpStatusMessageDelegate.Broadcast("Invalid confirmation code.", true);
					return;
				}
				ConfirmSignUpStatusMessageDelegate.Broadcast(ErrorMessage, true);
			}
			ConfirmSignUpStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
			return;
		}
		OnConfirmSignUpSucceeded.Broadcast();
	}
	else
	{
		ConfirmSignUpStatusMessageDelegate.Broadcast(HTTPStatusMessages::BadRequest, true);
	}
}

void UPortalManager::RefreshToken(const FString& RefreshToken)
{
	check(APIData);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	if (!Request->OnProcessRequestComplete().IsBoundToObject(this))
	{
		Request->OnProcessRequestComplete().BindUObject(this, &ThisClass::RefreshToken_Response);
	}
	const FString APIUrl = APIData->GetAPIEndPoint(DedicatedServersTags::PortalAPI::SignIn);
	Request->SetURL(APIUrl);
	Request->SetVerb(TEXT("POST"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	
	TMap<FString, FString> Params = {
		{ TEXT("refreshToken"),  RefreshToken}
	};
	const FString SerializedContent = SerializeJsonContent(Params);
	
	Request->SetContentAsString(SerializedContent);
	Request->ProcessRequest();
}

void UPortalManager::RefreshToken_Response(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
	if (!bWasSuccessful) return;
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
	if (FJsonSerializer::Deserialize(JsonReader, JsonObject))
	{
		if (ContainsError(JsonObject)) return;
		
		FDSInitiateAuthResponse InitiateAuthResponse;
		FJsonObjectConverter::JsonObjectToUStruct(JsonObject.ToSharedRef(), &InitiateAuthResponse);
		InitiateAuthResponse.Dump();
		
		APlayerController* LocalPlayerController = GEngine->GetFirstLocalPlayerController(GetWorld());
		if (IsValid(LocalPlayerController))
		{
			ULocalPlayer* LocalPlayer = LocalPlayerController->GetLocalPlayer();
			if (IsValid(LocalPlayer))
			{
				UDSLocalPlayerSubsystem* LocalPlayerSubsystem = GetLocalPlayerSubsystem();
				if (IsValid(LocalPlayerSubsystem))
				{
					LocalPlayerSubsystem->UpdateTokens(InitiateAuthResponse.AuthenticationResult.AccessToken, InitiateAuthResponse.AuthenticationResult.IdToken);
				}
			}
		}
	}
}

void UPortalManager::SignOut(const FString& AccessToken)
{
	check(APIData);
	TSharedRef<IHttpRequest> Request = FHttpModule::Get().CreateRequest();
	if (!Request->OnProcessRequestComplete().IsBoundToObject(this))
	{
		Request->OnProcessRequestComplete().BindUObject(this, &ThisClass::SignOut_Response);
	}
	const FString APIUrl = APIData->GetAPIEndPoint(DedicatedServersTags::PortalAPI::SignOut);
	Request->SetURL(APIUrl);
	Request->SetVerb(TEXT("POST"));
	Request->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
	
	TMap<FString, FString> Params = {
		{ TEXT("accessToken"),  AccessToken}
	};
	const FString SerializedContent = SerializeJsonContent(Params);
	
	Request->SetContentAsString(SerializedContent);
	Request->ProcessRequest();
}

void UPortalManager::SignOut_Response(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
	if (!bWasSuccessful) return;
	
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(Response->GetContentAsString());
	if (FJsonSerializer::Deserialize(JsonReader, JsonObject))
	{
		if (ContainsError(JsonObject))
		{
			return;
		}
	}
	if (UDSLocalPlayerSubsystem* LocalPlayerSubsystem = GetLocalPlayerSubsystem(); IsValid(LocalPlayerSubsystem))
	{
		LocalPlayerSubsystem->Username.Empty();
		LocalPlayerSubsystem->Email.Empty();
		LocalPlayerSubsystem->Password.Empty();
	}
	APlayerController* LocalPlayerController = GEngine->GetFirstLocalPlayerController(GetWorld());
	if (IHUDManagement* HUDManagement = Cast<IHUDManagement>(LocalPlayerController->GetHUD()))
	{
		HUDManagement->OnSignOut();
	}
}

void UPortalManager::QuitGame()
{
	APlayerController* LocalPlayerController = GEngine->GetFirstLocalPlayerController(GetWorld());
	if (IsValid(LocalPlayerController))
	{
		UKismetSystemLibrary::QuitGame(this, LocalPlayerController, EQuitPreference::Quit, false);
	}
}
