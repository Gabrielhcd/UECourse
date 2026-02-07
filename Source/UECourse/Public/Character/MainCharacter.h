// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/HitInterface.h"
#include <Character/CharacterTypes.h>
#include "MainCharacter.generated.h"

class AWeaponMelee;
class UAttributeComponent;
class UAnimMontage;

UCLASS()
class UECOURSE_API AMainCharacter : public ACharacter, public IHitInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMainCharacter();
	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void GetHit_Implementation(const FVector& ImpactPoint, AActor* hitter) override;
	virtual void Attack();

	UFUNCTION(BlueprintNativeEvent)
	void Die();
	
	//Montage functions
	void PlaHitReactMontage(const FName& sectionName);
	void DirectionalHitReact(const FVector& impactPoint);
	
	
	void PlayHitSound(const FVector& impactPoint);
	void SpawnHitParticles(const FVector& impactPoint);
	virtual void HandleDamage(float damageAmount);

	void PlayMontageSection(UAnimMontage* montage, const FName& sectionName);
	int32 PlayRandomMontageSection(UAnimMontage* montage, const TArray<FName>& sectionNames);
	virtual int32 PlayMontageAttackEnemy();
	virtual int32 PlayMontageAttack();
	virtual void PlayDodgeMontage();
	void StopAttackMontage();

	UFUNCTION(BlueprintCallable)
	FVector GetTranslationWarpTarget();

	UFUNCTION(BlueprintCallable)
	FVector GetRotationWarpTarget();

	virtual int32 PlayDeadMontage();
	void DisableCapsule();

	virtual bool CanAttack();
	bool IsAlive();

	UFUNCTION(BlueprintCallable)
	virtual void AttackEnd();

	UFUNCTION(BlueprintCallable)
	virtual void DodgeEnd();

	void DisableMeshCollision();

	UPROPERTY(VisibleAnywhere, Category = "Weapon")
	AWeaponMelee* equippedWeapon;


	//Montage variables
	UPROPERTY(EditDefaultsOnly, Category = "Montages")
	UAnimMontage* attackAminMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy | Montages")
	UAnimMontage* hitReactMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy | Montages")
	UAnimMontage* deadMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy | Montages")
	UAnimMontage* dodgeMontage;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TArray<FName> attackMontageSections;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TArray<FName> deadMontageSections;

	UPROPERTY(BlueprintReadOnly)
	TEnumAsByte<EDeathPose> deathPose;

	//Attributes
	UPROPERTY(VisibleAnywhere, Category = "Attributes")
	UAttributeComponent* attributes;

	//Hit VFX and SFX
	UPROPERTY(EditAnywhere, Category = "Enemy | Sounds")
	USoundBase* hitSound;

	UPROPERTY(EditAnywhere, Category = "VFX")
	UParticleSystem* hitParticles;
	
	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	AActor* combatTarget;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double warpTargetDistance = 75.f;
public:
	//Weapon collision functions
	UFUNCTION(BlueprintCallable)
	void SetWeaponCollisionEnabled(ECollisionEnabled::Type collisionEnabled);

	FORCEINLINE TEnumAsByte<EDeathPose> GetDeathPose() const { return deathPose; }

};
