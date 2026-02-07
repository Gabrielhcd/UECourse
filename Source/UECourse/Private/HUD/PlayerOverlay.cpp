// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/PlayerOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UPlayerOverlay::SetHealthBarPercent(float percent)
{
	if (HealthProgressBar)
	{
		HealthProgressBar->SetPercent(percent);
	}
}

void UPlayerOverlay::SetStaminaBarPercent(float percent)
{
	if (StaminaProgressBar)
	{
		StaminaProgressBar->SetPercent(percent);
	}
}

void UPlayerOverlay::SetGold(int32 gold)
{
	if (GoldText)
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("%d"), gold)));
	}
}

void UPlayerOverlay::SetSouls(int32 souls)
{
	if (SoulsText)
	{
		SoulsText->SetText(FText::FromString(FString::Printf(TEXT("%d"), souls)));
	}
}
