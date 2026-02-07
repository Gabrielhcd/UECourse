// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/HealthBarComponent.h"
#include "HUD/HealthBar.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UHealthBarComponent::SetHealthPercent(float percent)
{
	if (healthBarWidget == nullptr)
	{
		healthBarWidget = Cast<UHealthBar>(GetUserWidgetObject());
	}
	
	if (healthBarWidget && healthBarWidget->HealthBar)
	{
		healthBarWidget->HealthBar->SetPercent(percent);
	}
}

void UHealthBarComponent::SetDamageDoneInAttack(float weaponDamage)
{
	if (damageDoneText == nullptr)
	{
		damageDoneText = Cast<UHealthBar>(GetUserWidgetObject());
	}
	if (damageDoneText && damageDoneText->DamageDone)
	{
		FText damageDone = FText::AsNumber(weaponDamage);
		damageDoneText->DamageDone->SetText(damageDone);
	}
}
