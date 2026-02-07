#pragma once

UENUM(BlueprintType)
enum class EWeaponStyle : uint8
{
	WS_Default UMETA(DisplayName = "Default"),
	WS_OneHandedWeapon UMETA(DisplayName = "OneHandedWeapon"),
	WS_TwoHandedWeapon UMETA(DisplayName = "TwoHandedWeapon")
};

UENUM(BlueprintType)
enum class EWeaponArchetype : uint8
{
	WA_Default UMETA(DisplayName = "Default"),
	WA_LongSword UMETA(DisplayName = "LongSword"),
	WA_GreatSword UMETA(DisplayName = "GreatSword")
};