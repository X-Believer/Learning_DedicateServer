// Fill out your copyright notice in the Description page of Project Settings.
#include "UI/Portal/PortalHUD.h"
#include "UI/Portal/SignIn/SignInOverlay.h"

void APortalHUD::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PlayerController = GetOwningPlayerController();
	SignInOverlay = CreateWidget<USignInOverlay>(PlayerController, SignInOverlayClass);
	
	if (IsValid(SignInOverlay))
	{
		SignInOverlay->AddToViewport();
	}
	
	FInputModeGameAndUI InputMode;
	PlayerController->SetInputMode(InputMode);
	PlayerController->SetShowMouseCursor(true);
}
