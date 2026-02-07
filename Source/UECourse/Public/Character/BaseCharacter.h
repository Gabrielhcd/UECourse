// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MainCharacter.h"
#include "InputActionValue.h"
#include "CharacterTypes.h"
#include "Interfaces/PickUpInterface.h"
#include "BaseCharacter.generated.h"

//IA & IMC
class UInputMappingContext;
class UInputAction;

//Character Mesh, camera and capsule default
class USpringArmComponent;
class UCameraComponent;

class AItem;

//Class for montages
class UAnimMontage;

class UPlayerOverlay;
class ASoul;
class ATreasure;

UCLASS()
class UECOURSE_API ABaseCharacter : public AMainCharacter, public IPickUpInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ABaseCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Input Actions
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* movementAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* lookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* jumpAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* eKeyAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* dodgeAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* attackAction;

	//Input Mapping Context
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* characterMvmtContext;

	//Callbacks for inputs
	void Move(const FInputActionValue& value);
	void Look(const FInputActionValue& value);
	void EKeyPressed();
	virtual void Attack() override;
	void AttackCombo();
	void Dodge();

	bool HasStamina();

	/*
	Play montage functions
	*/
	void PlayEquipMontage(FName sectionName);
	virtual void Die_Implementation() override;

	//Montage notify
	virtual void AttackEnd() override;
	virtual void DodgeEnd() override;
	void EquipWeapon(AWeaponMelee* weapon);
	virtual bool CanAttack() override;
	bool CanDisarm();
	bool CanArm();
	void Disarm();
	void Arm();

	UFUNCTION(BlueprintCallable)
	void AttachWeaponToBack();

	UFUNCTION(BlueprintCallable)
	void AttachWeaponToHand();

	UFUNCTION(BlueprintCallable)
	void FinishedEquipping();

	UFUNCTION(BlueprintCallable)
	void HitReactEnd();
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void Jump() override;
	bool IsUnoccupied();
	//IHitInterface
	virtual void GetHit_Implementation(const FVector& impactPoint, AActor* hitter) override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator, AActor* DamageCauser) override;

	void SetHUDHealth();

	virtual void SetOverlappingItem(class AItem* item) override;
	virtual void AddSouls(ASoul* soul) override;
	virtual void AddGold(ATreasure* treasure) override;

	//Getters and Setters for overlappign items interactions
	FORCEINLINE ECharacterState GetCharacterState() const { return characterState; }
	FORCEINLINE EActionState GetActionState() const { return actionState; }

	

private:
	//States
	ECharacterState characterState = ECharacterState::ECS_Unequipped;

	//Current action
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	EActionState actionState = EActionState::EAS_Unoccupied;

	UPROPERTY(VisibleAnywhere)
	USpringArmComponent* springArmComponent;

	UPROPERTY(VisibleAnywhere)
	UCameraComponent* viewCamera;

	UPROPERTY(VisibleInstanceOnly)
	AItem* overlappingItem;

	/*
	Animation montages
	*/
	UPROPERTY(EditDefaultsOnly, Category = "Montages")
	UAnimMontage* equipMontage;

	//Combo counter
	UPROPERTY()
	int attackAnimCounter = 0;

	UPROPERTY();
	UPlayerOverlay* playerOverlay;
};
