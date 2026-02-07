// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/MainCharacter.h"

#include "Items/Weapons/WeaponMelee.h"

#include "Components/BoxComponent.h"
#include "Components/AttributeComponent.h"
#include "Components/CapsuleComponent.h"
//Sounds and VFX
#include "Kismet/GameplayStatics.h"
#include <Character/CharacterTypes.h>

#include "UECourse/DebugMacros.h"

// Sets default values
AMainCharacter::AMainCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	attributes = CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
}

// Called when the game starts or when spawned
void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMainCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMainCharacter::GetHit_Implementation(const FVector& ImpactPoint, AActor* hitter)
{
	if (IsAlive() && hitter)
	{
		DirectionalHitReact(hitter->GetActorLocation());
	}
	else Die();

	PlayHitSound(ImpactPoint);
	SpawnHitParticles(ImpactPoint);
}

void AMainCharacter::Attack()
{
	if (combatTarget && combatTarget->ActorHasTag(FName("Dead")))
	{
		combatTarget = nullptr;
	}
}

void AMainCharacter::PlaHitReactMontage(const FName& sectionName)
{
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance && hitReactMontage)
	{
		animInstance->Montage_Play(hitReactMontage);
		animInstance->Montage_JumpToSection(sectionName, hitReactMontage);
	}
}

void AMainCharacter::DirectionalHitReact(const FVector& impactPoint)
{
	const FVector forward = GetActorForwardVector();
	const FVector impactLower(impactPoint.X, impactPoint.Y, GetActorLocation().Z);
	const FVector ToHit = (impactLower - GetActorLocation()).GetSafeNormal();

	//forward * toHit = |forward||toHit| * cos(theta)
	//|forward|, |toHit| = 1, so forward * toHit = cos(theta)	
	const double cosTheta = FVector::DotProduct(forward, ToHit);

	//ake the inverse cosine (arc-cosine) of cos(theta) to get theta
	double theta = FMath::Acos(cosTheta);

	//convert radians to degrees
	theta = FMath::RadiansToDegrees(theta);

	//if CP points down theta should be negative
	const FVector crossProduct = FVector::CrossProduct(forward, ToHit);
	if (crossProduct.Z < 0)
	{
		theta *= -1.f;
	}

	FName section("FromBack");

	if (theta >= -45.f && theta < 45.f)
	{
		section = FName("FromFront");
	}
	else if (theta >= -135.f && theta < -45.f)
	{
		section = FName("FromLeft");
	}
	else if (theta >= 45.f && theta < 135.f)
	{
		section = FName("FromRight");
	}

	PlaHitReactMontage(section);

	/*UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation() + crossProduct * 100, 20.f, FColor::Blue, 5.f);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 5.f, FColor::Emerald, FString::Printf(TEXT("Theta: %f"), theta));
	}

	UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation() + forward * 60.f, 20.f, FColor::Red, 5.f);
	UKismetSystemLibrary::DrawDebugArrow(this, GetActorLocation(), GetActorLocation() + ToHit * 60.f, 20.f, FColor::Red, 5.f);
	*/
}

void AMainCharacter::PlayHitSound(const FVector& impactPoint)
{
	if (hitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, hitSound, impactPoint);
	}
}

void AMainCharacter::SpawnHitParticles(const FVector& impactPoint)
{
	if (hitParticles)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), hitParticles, impactPoint);
	}
}

void AMainCharacter::HandleDamage(float damageAmount)
{
	if (attributes)
	{
		attributes->ReceiveDamage(damageAmount);
	}
}

void AMainCharacter::PlayMontageSection(UAnimMontage* montage, const FName& sectionName)
{
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance && montage)
	{
		animInstance->Montage_Play(montage);
		animInstance->Montage_JumpToSection(sectionName, montage);
	}
}

int32 AMainCharacter::PlayRandomMontageSection(UAnimMontage* montage, const TArray<FName>& sectionNames)
{
	if (sectionNames.Num() <= 0) return -1;
	const int32 maxSectionIndex = sectionNames.Num() - 1;
	const int32 selection = FMath::RandRange(0, maxSectionIndex);
	PlayMontageSection(montage, sectionNames[selection]);
	return selection;
}

int32 AMainCharacter::PlayMontageAttackEnemy()
{
	return PlayRandomMontageSection(attackAminMontage, attackMontageSections);
}

int32 AMainCharacter::PlayMontageAttack()
{
	return PlayRandomMontageSection(equippedWeapon->GetWeaponAttackAnimMontage(), attackMontageSections);
}

void AMainCharacter::StopAttackMontage()
{
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance)
	{
		animInstance->Montage_Stop(0.25f, attackAminMontage);
	}
}

FVector AMainCharacter::GetTranslationWarpTarget()
{
	if (combatTarget == nullptr) return FVector();
	
	const FVector combatTargetLocation = combatTarget->GetActorLocation();
	const FVector location = GetActorLocation();
	FVector targetToMe = (location - combatTargetLocation).GetSafeNormal();
	targetToMe *= warpTargetDistance;
	return combatTargetLocation + targetToMe;
}

FVector AMainCharacter::GetRotationWarpTarget()
{
	if (combatTarget)
	{
		return combatTarget->GetActorLocation();
	}
	return FVector();
}

int32 AMainCharacter::PlayDeadMontage()
{
	const int32 selection = PlayRandomMontageSection(deadMontage, deadMontageSections);
	TEnumAsByte<EDeathPose> pose(selection);
	if (pose < EDeathPose::EDP_MAX)
	{
		deathPose = pose;
	}

	return selection;
}

void AMainCharacter::PlayDodgeMontage() 
{
	PlayMontageSection(dodgeMontage, FName("Default"));
}

void AMainCharacter::DisableCapsule()
{
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

bool AMainCharacter::CanAttack()
{
	return false;
}

bool AMainCharacter::IsAlive()
{
	return attributes && attributes->IsAlive();
}

void AMainCharacter::AttackEnd()
{

}

void AMainCharacter::DodgeEnd()
{
}

void AMainCharacter::DisableMeshCollision()
{
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AMainCharacter::Die_Implementation()
{
	Tags.Add(FName("Dead"));
	PlayDeadMontage();
}

void AMainCharacter::SetWeaponCollisionEnabled(ECollisionEnabled::Type collisionEnabled)
{
	if (equippedWeapon && equippedWeapon->GetWeaponBox())
	{
		equippedWeapon->GetWeaponBox()->SetCollisionEnabled(collisionEnabled);
		equippedWeapon->ignoreActors.Empty();
	}
}


