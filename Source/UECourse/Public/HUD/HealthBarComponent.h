// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "HealthBarComponent.generated.h"

/**
 * 
 */
UCLASS()
class UECOURSE_API UHealthBarComponent : public UWidgetComponent
{
	GENERATED_BODY()
	
public:
	void SetHealthPercent(float percent);
	void SetDamageDoneInAttack(float weaponDamage);

private:
	UPROPERTY()
	class UHealthBar* healthBarWidget;

	UPROPERTY()
	class UHealthBar* damageDoneText;
};
