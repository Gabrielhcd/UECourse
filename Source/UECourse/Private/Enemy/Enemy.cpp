// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/Enemy.h"
//Components
#include "Components/SkeletalMeshComponent.h"
#include "Components/AttributeComponent.h"

//Drawed debugging
//#include "Kismet/KismetSystemLibrary.h"
#include "UECourse/DebugMacros.h"

//widget
#include "HUD/HealthBarComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
//AI
#include "AIController.h"
//Pawn sensing
#include "Perception/PawnSensingComponent.h"
//Items
#include "Items/Weapons/WeaponMelee.h"
#include "Items/Soul.h"

// Sets default values
AEnemy::AEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);

	healthBarWidget = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBar"));
	healthBarWidget->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	pawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
	pawnSensing->SightRadius = 4000.f;
	pawnSensing->SetPeripheralVisionAngle(45.f);

}

// Called when the game starts or when spawned
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	if (pawnSensing) pawnSensing->OnSeePawn.AddDynamic(this, &AEnemy::PawnSeen);
	InitializeEnemy();
	Tags.Add(FName("Enemy"));
}

void AEnemy::SpawnDefaultWeapon()
{
	UWorld* world = GetWorld();
	if (world && weaponClass)
	{
		AWeaponMelee* defaultWeapon = world->SpawnActor<AWeaponMelee>(weaponClass);
		defaultWeapon->Equip(GetMesh(), FName("WeaponSocket"), this, this);
		equippedWeapon = defaultWeapon;
	}
}

// Called every frame
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsDead()) return;
	if (enemyState != EEnemyState::EES_Patrolling)
	{
		CheckCombatTarget();
	}
	else
	{
		CheckPatrolTarget();
	}
}

void AEnemy::Die_Implementation()
{
	Super::Die_Implementation();
	
	enemyState = EEnemyState::EES_Dead;
	ClearAttackTimer();
	HideHealthBar();
	DisableCapsule();
	SetLifeSpan(deathLifeSpan);
	GetCharacterMovement()->bOrientRotationToMovement = false;
	SetWeaponCollisionEnabled(ECollisionEnabled::NoCollision);
	SpawnSoul();
}

void AEnemy::SpawnSoul()
{
	UWorld* world = GetWorld();
	if (world && soulClass)
	{
		const FVector soulSpawnLocation = GetActorLocation() + FVector(0.f, 0.f, 125.f);
		ASoul* spawnedSoul = world->SpawnActor<ASoul>(soulClass, soulSpawnLocation, GetActorRotation());
		if (spawnedSoul)
		{
			spawnedSoul->SetSouls(attributes->GetSouls());
			spawnedSoul->SetOwner(this);
		}
	}
}

bool AEnemy::InTargetRange(AActor* target, double radius)
{
	if (target == nullptr) return false;
	const double distanceToTarget = (target->GetActorLocation() - GetActorLocation()).Size();
	return distanceToTarget <= radius;
}

void AEnemy::MoveToTarget(AActor* target)
{
	if (enemyController == nullptr || target == nullptr) return;
	
	FAIMoveRequest moveRequest;
	moveRequest.SetGoalActor(target);
	moveRequest.SetAcceptanceRadius(acceptanceRadius);
	enemyController->MoveTo(moveRequest);
	
}

AActor* AEnemy::ChoosePatrolTarget()
{
	TArray<AActor*> validTargets;

	for (AActor* target : patrolTargets)
	{
		if (target != patrolTarget)
		{
			validTargets.AddUnique(target);
		}
	}

	const int32 numberOfPatrolTargets = validTargets.Num();
	if (numberOfPatrolTargets < 0) return nullptr;
	const int32 targetSelection = FMath::RandRange(0, numberOfPatrolTargets - 1);
	return validTargets[targetSelection];
}

bool AEnemy::CanAttack()
{
	bool bCanAttack = IsInsideAttackRadius() &&
		!IsAttacking() &&
		!IsEngaged() &&
		!IsDead();

	return bCanAttack;
}

void AEnemy::HandleDamage(float damageAmount)
{
	Super::HandleDamage(damageAmount);

	if (attributes && healthBarWidget)
	{
		healthBarWidget->SetHealthPercent(attributes->GethealthPercent());
		healthBarWidget->SetDamageDoneInAttack(damageAmount);
	}
}

void AEnemy::AttackEnd()
{
	enemyState = EEnemyState::EES_NoState;
	CheckCombatTarget();
}

void AEnemy::PawnSeen(APawn* seenPawn)
{
	const bool bShouldChaseTarget = enemyState < EEnemyState::EES_Attacking && 
									enemyState != EEnemyState::EES_Dead && 
									enemyState != EEnemyState::EES_Chasing &&
									seenPawn->ActorHasTag(FName("EngageableTarget"));

	if (bShouldChaseTarget)
	{
		combatTarget = seenPawn;
		ClearPatrolTimer();
		ChaseTarget();
	}

}

void AEnemy::InitializeEnemy()
{
	enemyController = Cast<AAIController>(GetController());
	MoveToTarget(patrolTarget);
	HideHealthBar();
	SpawnDefaultWeapon();
}

void AEnemy::CheckPatrolTarget()
{
	if (InTargetRange(patrolTarget, patrolRadius))
	{
		patrolTarget = ChoosePatrolTarget();
		const float waitTime = FMath::RandRange(patrolWaitMin, patrolWaitMax);
		GetWorldTimerManager().SetTimer(patrolTimer, this, &AEnemy::PatrolTimerFinished, waitTime);
	}
}

void AEnemy::CheckCombatTarget()
{
	if (IsOutsideCombatRadius())
	{
		ClearAttackTimer();
		LoseInterest();

		if (!IsEngaged()) StartPatrolling();
		
	}
	else if (IsOutsideAttackRadius() && !IsChasing())
	{
		ClearAttackTimer();
		if (!IsEngaged()) ChaseTarget();
	}
	else if (CanAttack())
	{
		StartAttackTimer();
	}

}

void AEnemy::GetHit_Implementation(const FVector& impactPoint, AActor* hitter)
{
	//DRAW_SPHERE_COLOR(impactPoint, FColor::Orange, 5.f);
	Super::GetHit_Implementation(impactPoint, hitter);
	if (!IsDead()) ShowHealthBar();
	ClearPatrolTimer();
	ClearAttackTimer();
	SetWeaponCollisionEnabled(ECollisionEnabled::NoCollision);
	
	StopAttackMontage();
	if (IsInsideAttackRadius())
	{
	 	if (!IsDead()) StartAttackTimer();
	}
}

float AEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	HandleDamage(DamageAmount);
	combatTarget = EventInstigator->GetPawn();
	if (IsInsideAttackRadius())
	{
		enemyState = EEnemyState::EES_Attacking;
	}
	else if (IsOutsideAttackRadius())
	{
		ChaseTarget();
	}
	return DamageAmount;
}

void AEnemy::Destroyed()
{
	if (equippedWeapon)
	{
		equippedWeapon->Destroy();
	}
}

void AEnemy::Attack()
{
	Super::Attack();
	if (combatTarget == nullptr) return;
	enemyState = EEnemyState::EES_Engaged;
	PlayMontageAttackEnemy();
}

void AEnemy::PatrolTimerFinished()
{
	MoveToTarget(patrolTarget);
}

void AEnemy::HideHealthBar()
{
	if (healthBarWidget)
	{
		healthBarWidget->SetVisibility(false);
	}
}

void AEnemy::ShowHealthBar()
{
	if (healthBarWidget)
	{
		healthBarWidget->SetVisibility(true);
	}
}

void AEnemy::LoseInterest()
{
	combatTarget = nullptr;
	HideHealthBar();
}

void AEnemy::StartPatrolling()
{
	enemyState = EEnemyState::EES_Patrolling;
	GetCharacterMovement()->MaxWalkSpeed = patrollingSpeed;
	MoveToTarget(patrolTarget);
}

void AEnemy::ChaseTarget()
{
	enemyState = EEnemyState::EES_Chasing;
	GetCharacterMovement()->MaxWalkSpeed = chasingSpeed;
	MoveToTarget(combatTarget);
}

bool AEnemy::IsOutsideCombatRadius()
{
	return !InTargetRange(combatTarget, combatRadius);
}

bool AEnemy::IsOutsideAttackRadius()
{
	return !InTargetRange(combatTarget, attckRadius);
}

bool AEnemy::IsInsideAttackRadius()
{
	return InTargetRange(combatTarget, attckRadius);
}

bool AEnemy::IsChasing()
{
	return enemyState == EEnemyState::EES_Chasing;
}

bool AEnemy::IsAttacking()
{
	return enemyState == EEnemyState::EES_Attacking;
}

bool AEnemy::IsDead()
{
	return enemyState == EEnemyState::EES_Dead;
}

bool AEnemy::IsEngaged()
{
	return enemyState == EEnemyState::EES_Engaged;
}

void AEnemy::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(patrolTimer);
}

void AEnemy::StartAttackTimer()
{
	enemyState = EEnemyState::EES_Attacking;
	const float attackTime = FMath::RandRange(attackMin, attackMax);
	GetWorldTimerManager().SetTimer(attackTimer, this, &AEnemy::Attack, attackTime);
}

void AEnemy::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(attackTimer);
}

