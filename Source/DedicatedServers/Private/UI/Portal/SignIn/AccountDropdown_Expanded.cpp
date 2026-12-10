// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/SignIn/AccountDropdown_Expanded.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Player/DSLocalPlayerSubsystem.h"
#include "UI/Portal/PortalManager.h"

void UAccountDropdown_Expanded::NativeConstruct()
{
	Super::NativeConstruct();
	
	PortalManager = NewObject<UPortalManager>(this, PortalManagerClass);
	
	Button_SignOut->OnHovered.AddDynamic(this, &ThisClass::SignOutButtonHovered);
	Button_SignOut->OnUnhovered.AddDynamic(this, &ThisClass::SignOutButtonUnhovered);
	Button_SignOut->OnClicked.AddDynamic(this, &ThisClass::OnSignOutButtonClicked);
	
	UDSLocalPlayerSubsystem* LocalPlayerSubsystem = GetLocalPlayerSubsystem();
	if (IsValid(LocalPlayerSubsystem))
	{
		TextBlock_Email->SetText(FText::FromString(LocalPlayerSubsystem->Email));
	}
}

void UAccountDropdown_Expanded::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SignOutButtonUnhovered();
}

void UAccountDropdown_Expanded::SignOutButtonHovered()
{
	TextBlock_SignOutButtonText->SetColorAndOpacity(HoveredTextColor);
}

void UAccountDropdown_Expanded::SignOutButtonUnhovered()
{
	TextBlock_SignOutButtonText->SetColorAndOpacity(UnhoveredTextColor);
}

void UAccountDropdown_Expanded::OnSignOutButtonClicked()
{
	check(PortalManager);
	Button_SignOut->SetIsEnabled(false);
	UDSLocalPlayerSubsystem* LocalPlayerSubsystem = GetLocalPlayerSubsystem();
	if (IsValid(LocalPlayerSubsystem))
	{
		FDSAuthenticationResult AuthResult = LocalPlayerSubsystem->GetAuthResult();
		PortalManager->SignOut(AuthResult.AccessToken);
	}
}

void UAccountDropdown_Expanded::SetStyleTransparent() const
{
	FButtonStyle Style;
	FSlateBrush Brush;
	Brush.TintColor = FLinearColor(FLinearColor(0.f, 0.f, 0.f, 0.f));
	Style.Disabled = Brush;
	Style.Normal = Brush;
	Style.Hovered = Brush;
	Style.Pressed = Brush;
	Button_SignOut->SetStyle(Style);
}

UDSLocalPlayerSubsystem* UAccountDropdown_Expanded::GetLocalPlayerSubsystem() const
{
	APlayerController* PlayerController = Cast<APlayerController>(GetOwningPlayer());
	if (IsValid(PlayerController) && IsValid(PlayerController->GetLocalPlayer()))
	{
		return PlayerController->GetLocalPlayer()->GetSubsystem<UDSLocalPlayerSubsystem>();
	}
	return nullptr;
}
