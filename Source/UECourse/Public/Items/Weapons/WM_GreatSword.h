// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Weapons/WeaponMelee.h"
#include "WeaponType.h"
#include "WM_GreatSword.generated.h"

/**
 * 
 */
UCLASS()
class UECOURSE_API AWM_GreatSword : public AWeaponMelee
{
	GENERATED_BODY()

private:
	EWeaponStyle weaponStyle = EWeaponStyle::WS_TwoHandedWeapon;

protected:
	virtual EWeaponStyle EquipByType(USceneComponent* inParent) override;
	
};
