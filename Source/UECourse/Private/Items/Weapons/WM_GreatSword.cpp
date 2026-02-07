// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapons/WM_GreatSword.h"

EWeaponStyle AWM_GreatSword::EquipByType(USceneComponent* inParent)
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(inParent, TransformRules, "LeftHandSocket");
	return EWeaponStyle::WS_TwoHandedWeapon;
}
