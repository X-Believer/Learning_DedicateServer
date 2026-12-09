// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/SignIn/ConfirmSignUpPage.h"

#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"

void UConfirmSignUpPage::UpdateStatusMessage(const FString& Message, bool bShouldResetWidget)
{
	TextBlock_StatusMessage->SetText(FText::FromString(Message));
	if (bShouldResetWidget)
	{
		Button_ConfirmSignUp->SetIsEnabled(true);
	}
}

void UConfirmSignUpPage::ClearTextBoxes()
{
	TextBox_ConfirmationCode->SetText(FText::GetEmpty());
	TextBlock_StatusMessage->SetText(FText::GetEmpty());
	TextBlock_Destination->SetText(FText::GetEmpty());
}

void UConfirmSignUpPage::NativeConstruct()
{
	Super::NativeConstruct();
	TextBox_ConfirmationCode->OnTextChanged.AddDynamic(this, &ThisClass::UpdateConfirmSignUpButtonState);
}

void UConfirmSignUpPage::UpdateConfirmSignUpButtonState(const FText& Text)
{
	const FRegexPattern ConfirmationCodePattern(TEXT(R"(^\d{6}$)"));
	FRegexMatcher Matcher(ConfirmationCodePattern, Text.ToString());
	
	const bool bIsConfirmationCodeValid = Matcher.FindNext();
	Button_ConfirmSignUp->SetIsEnabled(bIsConfirmationCodeValid);
	if (!bIsConfirmationCodeValid)
	{
		TextBlock_StatusMessage->SetText(FText::FromString(TEXT("Confirmation code must be a 6-digit number.")));
	}
	else
	{
		TextBlock_StatusMessage->SetText(FText::GetEmpty());
	}
}
