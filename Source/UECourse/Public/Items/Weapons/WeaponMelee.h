// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Items/Item.h"
#include "WeaponType.h"
#include "WeaponMelee.generated.h"

class UBoxComponent;
/**
 * 
 */
UCLASS()
class UECOURSE_API AWeaponMelee : public AItem
{
	GENERATED_BODY()
	
protected:

	virtual void BeginPlay() override;

	//Weapon box overlap
	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	bool ActorIsSameType(AActor* OtherActor);

	void ExecuteGetHit(FHitResult& boxHit);

	UFUNCTION(BlueprintImplementableEvent)
	void CreateFields(const FVector& fieldLocation);

	UPROPERTY(EditDefaultsOnly, Category = "Montages")
	UAnimMontage* attackAminMontage;
public:
	AWeaponMelee();
	void Equip(USceneComponent* inParent, FName inSocketName, AActor* newOwner, APawn* newInstigator);

	void DisableSphereCollision();

	void AttachMeshToSocket(USceneComponent* inParent, const FName& inSocketName);

	UFUNCTION()
	virtual EWeaponStyle EquipByType(USceneComponent* inParent);

	FORCEINLINE EWeaponStyle GetWeaponStyle() const { return weaponStyle; }
	FORCEINLINE void SetWeaponStyle(EWeaponStyle equippedWeaponStyle) { weaponStyle = equippedWeaponStyle; }

	FORCEINLINE UBoxComponent* GetWeaponBox() const { return weaponBox; }
	
	FORCEINLINE EWeaponArchetype GetWeaponArchetype() const { return weaponArchetype; }
	FORCEINLINE UAnimMontage* GetWeaponAttackAnimMontage() const { return attackAminMontage; }

	TArray<AActor*> ignoreActors;
	
	UPROPERTY(EditAnywhere, Category = "Weapon Type")
	EWeaponStyle weaponStyle = EWeaponStyle::WS_OneHandedWeapon;

	UPROPERTY(EditAnywhere, Category = "Weapon Archetype")
	EWeaponArchetype weaponArchetype = EWeaponArchetype::WA_Default;
private:
	void BoxTrace(FHitResult& boxHit);

	UPROPERTY(EditAnywhere, Category = "Weapon Properties")
	FVector boxTraceExtent = FVector(5.f);
	
	UPROPERTY(EditAnywhere, Category = "Weapon Properties")
	bool bShowBoxDebug = false;
	
	UPROPERTY(VisibleAnywhere, Category = "Weapon Properties")
	UBoxComponent* weaponBox;

	UPROPERTY(VisibleAnywhere, Category = "Weapon Box")
	USceneComponent* boxTraceStart;

	UPROPERTY(VisibleAnywhere, Category = "Weapon Box")
	USceneComponent* boxTraceEnd;

	UPROPERTY(EditAnywhere, Category = "Weapon Properties")
	float damage = 20.f;
};
