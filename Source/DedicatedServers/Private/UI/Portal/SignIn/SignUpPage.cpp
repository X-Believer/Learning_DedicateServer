// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/SignIn/SignUpPage.h"

#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"

void USignUpPage::UpdateStatusMessage(const FString& Message, bool bShouldResetWidget)
{
	TextBlock_StatusMessage->SetText(FText::FromString(Message));
	if (bShouldResetWidget)
	{
		Button_SignUp->SetIsEnabled(true);
	}
}

void USignUpPage::ClearTextBoxes()
{
	TextBox_UserName->SetText(FText::GetEmpty());
	TextBox_Password->SetText(FText::GetEmpty());
	TextBox_ConfirmPassword->SetText(FText::GetEmpty());
	TextBox_Email->SetText(FText::GetEmpty());
}

void USignUpPage::NativeConstruct()
{
	Super::NativeConstruct();
	
	TextBox_UserName->OnTextChanged.AddDynamic(this, &ThisClass::UpdateSignUpButtonState);
	TextBox_Password->OnTextChanged.AddDynamic(this, &ThisClass::UpdateSignUpButtonState);
	TextBox_ConfirmPassword->OnTextChanged.AddDynamic(this, &ThisClass::UpdateSignUpButtonState);
	TextBox_Email->OnTextChanged.AddDynamic(this, &ThisClass::UpdateSignUpButtonState);
	Button_SignUp->SetIsEnabled(false);
}

void USignUpPage::UpdateSignUpButtonState(const FText& Text)
{
	const bool bIsUserNameValid = !TextBox_UserName->GetText().ToString().IsEmpty();
	const bool bPasswordsMatch = TextBox_Password->GetText().ToString().Equals(TextBox_ConfirmPassword->GetText().ToString());
	
	// Validate email format using a simple regex pattern
	const bool bIsEmailValid = IsValidEmail(TextBox_Email->GetText().ToString());
	FString StatusMessage;
	const bool bIsPasswordStrong = IsStrongPassword(TextBox_Password->GetText().ToString(), StatusMessage);
	if (!bIsPasswordStrong)
	{
		TextBlock_StatusMessage->SetText(FText::FromString(StatusMessage));
	}
	else if (!bIsEmailValid)
	{
		TextBlock_StatusMessage->SetText(FText::FromString(TEXT("Invalid email format.")));
	}
	else if (!bPasswordsMatch)
	{
		TextBlock_StatusMessage->SetText(FText::FromString(TEXT("Passwords do not match.")));
	}
	else if (!bIsUserNameValid)
	{
		TextBlock_StatusMessage->SetText(FText::FromString(TEXT("Username cannot be empty.")));
	}
	else
	{
		TextBlock_StatusMessage->SetText(FText::GetEmpty());
	}
	Button_SignUp->SetIsEnabled(bIsEmailValid && bPasswordsMatch && bIsUserNameValid && bIsPasswordStrong);
}

bool USignUpPage::IsValidEmail(const FString& Email) const
{
	const FRegexPattern EmailPattern(TEXT(R"((^[^\s@]+@[^@\s]+\.[A-Za-z]{2,}$))"));
	
	FRegexMatcher Matcher(EmailPattern, Email);
	return Matcher.FindNext();
}

bool USignUpPage::IsStrongPassword(const FString& Password, FString& OutErrorMessage)
{
	const FRegexPattern NumberPattern(TEXT(R"(\d)"));
	const FRegexPattern UppercasePattern(TEXT(R"([A-Z])"));
	const FRegexPattern LowercasePattern(TEXT(R"([a-z])"));
	const FRegexPattern SpecialCharPattern(TEXT(R"([^\w\s])"));
	const FRegexPattern LengthPattern(TEXT(R"(.{8,})"));
	
	FRegexMatcher NumberMatcher(NumberPattern, Password);
	FRegexMatcher UppercaseMatcher(UppercasePattern, Password);
	FRegexMatcher LowercaseMatcher(LowercasePattern, Password);
	FRegexMatcher SpecialCharMatcher(SpecialCharPattern, Password);
	FRegexMatcher LengthMatcher(LengthPattern, Password);
	
	if (!LengthMatcher.FindNext())
	{
		OutErrorMessage = TEXT("Password must be at least 8 characters long.");
		return false;
	}
	if (!NumberMatcher.FindNext())
	{
		OutErrorMessage = TEXT("Password must contain at least one number.");
		return false;
	}
	if (!UppercaseMatcher.FindNext())
	{
		OutErrorMessage = TEXT("Password must contain at least one uppercase letter.");
		return false;
	}
	if (!LowercaseMatcher.FindNext())
	{
		OutErrorMessage = TEXT("Password must contain at least one lowercase letter.");
		return false;
	}
	if (!SpecialCharMatcher.FindNext())
	{
		OutErrorMessage = TEXT("Password must contain at least one special character.");
		return false;
	}
	return true;
}


