// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AccountDropdown_Expanded.generated.h"

class UDSLocalPlayerSubsystem;
class UPortalManager;
class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class DEDICATEDSERVERS_API UAccountDropdown_Expanded : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UPortalManager> PortalManagerClass;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> Button_SignOut;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock_SignOutButtonText;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TextBlock_Email;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AccountDropdown_Expanded")
	FSlateColor HoveredTextColor;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="AccountDropdown_Expanded")
	FSlateColor UnhoveredTextColor;
	
protected:
	virtual void NativeConstruct() override;
	
	virtual void NativePreConstruct() override;
	
	UFUNCTION()
	void SignOutButtonHovered();
	
	UFUNCTION()
	void SignOutButtonUnhovered();
	
	UFUNCTION()
	void OnSignOutButtonClicked();
	
private:
	UPROPERTY()
	TObjectPtr<UPortalManager> PortalManager;
	
	void SetStyleTransparent() const;
	
	UDSLocalPlayerSubsystem* GetLocalPlayerSubsystem() const;
	
};
