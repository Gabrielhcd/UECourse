// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Character/MainCharacter.h"
#include "Character/CharacterTypes.h"
#include "Enemy.generated.h"

class UHealthBarComponent;
class UPawnSensingComponent;


UCLASS()
class UECOURSE_API AEnemy : public AMainCharacter
{
	GENERATED_BODY()

public:
	AEnemy();
	//<AActor>
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
		class AController* EventInstigator, AActor* DamageCauser) override;
	virtual void Destroyed() override;
	//
	
	//IHitInterface
	virtual void GetHit_Implementation(const FVector& impactPoint, AActor* hitter) override;
	//
	virtual void Attack() override;

private:
	//+AI behavior
	void InitializeEnemy();
	void CheckPatrolTarget();
	void CheckCombatTarget();
	void HideHealthBar();
	void ShowHealthBar();
	void LoseInterest();
	void StartPatrolling();
	void ChaseTarget();
	bool IsOutsideCombatRadius();
	bool IsOutsideAttackRadius();
	bool IsInsideAttackRadius();
	bool IsChasing();
	bool IsAttacking();
	bool IsDead();
	bool IsEngaged();
	void ClearPatrolTimer();
	//-Combat
	void StartAttackTimer();
	void ClearAttackTimer();

	void SpawnDefaultWeapon();
	
	//Components
	UPROPERTY(VisibleAnywhere)
	UPawnSensingComponent* pawnSensing;

	//HUD
	UPROPERTY(VisibleAnywhere)
	UHealthBarComponent* healthBarWidget;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<class AWeaponMelee> weaponClass;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double combatRadius = 500.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double attckRadius = 250.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	double acceptanceRadius = 50.f;

	/*Navigation*/
	UPROPERTY()
	class AAIController* enemyController;

	UPROPERTY(EditInstanceOnly, Category = "AI Navigation")
	AActor* patrolTarget;

	UPROPERTY(EditInstanceOnly, Category = "AI Navigation")
	TArray<AActor*> patrolTargets;

	UPROPERTY(VisibleAnywhere)
	float damageDoneText = 0;

	UPROPERTY(EditAnywhere)
	double patrolRadius = 200.f;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float patrolWaitMin = 5.f;

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float patrolWaitMax = 10.f;

	UPROPERTY()
	FTimerHandle patrolTimer;

	FTimerHandle attackTimer;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float attackMin = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float attackMax = 1.f;

	//Movement speed
	UPROPERTY(EditAnywhere, Category = "Combat")
	float patrollingSpeed = 125.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float chasingSpeed = 300.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<class ASoul> soulClass;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Play montages
	virtual void Die_Implementation() override;

	void SpawnSoul();

	//AI behavior
	bool InTargetRange(AActor* target, double radius);
	void MoveToTarget(AActor* target);
	AActor* ChoosePatrolTarget();
	void PatrolTimerFinished();

	virtual bool CanAttack() override;

	virtual void HandleDamage(float damageAmount) override;

	virtual void AttackEnd() override;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float deathLifeSpan = 5.f;

	//Pawn sensing
	UFUNCTION()
	void PawnSeen(APawn* seenPawn);	

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	EEnemyState enemyState = EEnemyState::EES_Patrolling;

};
