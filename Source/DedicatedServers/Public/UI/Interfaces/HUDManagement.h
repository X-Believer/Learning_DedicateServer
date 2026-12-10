// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HUDManagement.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UHUDManagement : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DEDICATEDSERVERS_API IHUDManagement
{
	GENERATED_BODY()

public:
	
	UFUNCTION()
	virtual void OnSignIn() = 0;
	
	UFUNCTION()
	virtual void OnSignOut() = 0;
};
