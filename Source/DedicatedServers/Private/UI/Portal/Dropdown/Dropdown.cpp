// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Portal/Dropdown/Dropdown.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"

void UDropdown::NativeConstruct()
{
	Super::NativeConstruct();
	
	Button_Expand->OnClicked.AddDynamic(this, &ThisClass::ToggleDropdown);
	Button_Expand->OnHovered.AddDynamic(this, &ThisClass::Hover);
	Button_Expand->OnUnhovered.AddDynamic(this, &ThisClass::Unhover);
}

void UDropdown::SetStyleTransparent() const
{
	FButtonStyle Style;
	FSlateBrush Brush;
	Brush.TintColor = FLinearColor(FLinearColor(0.f, 0.f, 0.f, 0.f));
	Style.Disabled = Brush;
	Style.Normal = Brush;
	Style.Hovered = Brush;
	Style.Pressed = Brush;
	Button_Expand->SetStyle(Style);
}

void UDropdown::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SetStyleTransparent();
	Collapse();
	Unhover();
}

void UDropdown::ToggleDropdown()
{
	if (bIsExpanded)
	{
		Collapse();
	}
	else
	{
		Expand();
	}
}

void UDropdown::Expand()
{
	WidgetSwitcher->SetActiveWidget(ExpandedWidget);
	bIsExpanded = true;
	Image_Triangle->SetBrush(Triangle_Up);
}

void UDropdown::Collapse()
{
	WidgetSwitcher->SetActiveWidget(CollapsedWidget);
	bIsExpanded = false;
	Image_Triangle->SetBrush(Triangle_Down);
}

void UDropdown::Hover()
{
	TextBlock_ButtonText->SetColorAndOpacity(HoveredTextColor);
}

void UDropdown::Unhover()
{
	TextBlock_ButtonText->SetColorAndOpacity(UnhoveredTextColor);
}
