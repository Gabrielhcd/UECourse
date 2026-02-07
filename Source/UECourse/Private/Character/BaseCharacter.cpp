// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacter.h"
#include "Components/InputComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AttributeComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Items/Item.h"
#include "Items/Soul.h"
#include "Items/Treasure.h"
#include "Items/Weapons/WeaponMelee.h"
#include "WeaponType.generated.h"
#include "Camera/CameraComponent.h"
#include "Animation/AnimMontage.h"
#include "HUD/CharacterHUD.h"
#include "HUD/PlayerOverlay.h"
#include "UECourse/DebugMacros.h"

// Sets default values
ABaseCharacter::ABaseCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	springArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	springArmComponent->SetupAttachment(GetRootComponent());

	viewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraView"));
	viewCamera->SetupAttachment(springArmComponent);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetMesh()->SetCollisionObjectType(ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToAllChannels(ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 380.f, 0.f);

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	attackAnimCounter = 0;
}

// Called when the game starts or when spawned
void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	Tags.Add(FName("EngageableTarget"));

	if (APlayerController* playerController = Cast<APlayerController>(GetController()))
	{
		ACharacterHUD* characterHUD = Cast<ACharacterHUD>(playerController->GetHUD());
		if (characterHUD)
		{
			playerOverlay = characterHUD->GetPlayerOverlay();
			if (playerOverlay && attributes)
			{
				playerOverlay->SetHealthBarPercent(attributes->GethealthPercent());
				playerOverlay->SetStaminaBarPercent(1.f);
				playerOverlay->SetGold(0);
				playerOverlay->SetSouls(0);
			}
		}
		if (UEnhancedInputLocalPlayerSubsystem* localPlayerSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(playerController->GetLocalPlayer())) 
		{
			localPlayerSubsystem->AddMappingContext(characterMvmtContext, 0);
		}
	}
	
}

void ABaseCharacter::Move(const FInputActionValue& value)
{
	if (actionState != EActionState::EAS_Unoccupied) return;

	if (!GetController()) return;
	if (actionState == EActionState::EAS_Attacking) return;

	const FVector2D movementVector = value.Get<FVector2D>();

	const FRotator rotation = GetController()->GetControlRotation();
	const FRotator yawRotation(0.f, rotation.Yaw, 0.f);

	const FVector forward = FRotationMatrix(yawRotation).GetUnitAxis(EAxis::X);
	const FVector right = FRotationMatrix(yawRotation).GetUnitAxis(EAxis::Y);
	
	AddMovementInput(forward, movementVector.Y);
	AddMovementInput(right, movementVector.X);
	
}

void ABaseCharacter::Look(const FInputActionValue& value)
{
	const FVector2D lookAxisVector = value.Get<FVector2D>();

	AddControllerPitchInput(lookAxisVector.Y);
	AddControllerYawInput(lookAxisVector.X);
}

void ABaseCharacter::EKeyPressed()
{
	AWeaponMelee* overlappingWeapon = Cast<AWeaponMelee>(overlappingItem);
	if (overlappingWeapon) 
	{
		if (equippedWeapon)
		{
			equippedWeapon->Destroy();
		}
		EquipWeapon(overlappingWeapon);
	} 
	else
	{
		if (CanDisarm()) Disarm();
		else if (CanArm()) Arm();
	}
	
		//Multiple weapons logic
	/*AWeaponMelee* overlappingWeapon = Cast<AWeaponMelee>(overlappingItem);
	ECharacterState equippedWeaponType = ECharacterState::ECS_Unequipped;
	if (overlappingWeapon)
	{
		EWeaponStyle equippedWT = overlappingWeapon->EquipByType(GetMesh());
		if (equippedWT == EWeaponStyle::WS_OneHandedWeapon)
		{
			overlappingWeapon->Equip(GetMesh(), FName("RightHandSocket"), this, this);
			characterState = ECharacterState::ECS_EquippedOneHandedWeapon;
			equippedWeaponType = characterState;
		}
		if (equippedWT == EWeaponStyle::WS_TwoHandedWeapon)
		{
			overlappingWeapon->Equip(GetMesh(), FName("RightHandSocketGS"), this, this);
			characterState = ECharacterState::ECS_EquippedTwoHandedWeapon;
			equippedWeaponType = characterState;
		}
		overlappingItem = nullptr;
		equippedWeapon = overlappingWeapon;
	}
	else
	{
		if (CanDisarm())
		{
			UE_LOG(LogTemp, Warning, TEXT("CanDisarm"));
			PlayEquipMontage(FName("Unequip"));
			characterState = ECharacterState::ECS_Unequipped;
			actionState = EActionState::EAS_EquippingWeapon;
		}
		else if (CanArm())
		{
			UE_LOG(LogTemp, Warning, TEXT("CanArm"));
			PlayEquipMontage(FName("Equip"));
			characterState = equippedWeaponType;
			actionState = EActionState::EAS_EquippingWeapon;
		}
	}*/
	
}

void ABaseCharacter::Attack()
{
	Super::Attack();
	if (CanAttack())
	{
		PlayMontageAttack();
		actionState = EActionState::EAS_Attacking;
	}
}
void ABaseCharacter::AttackCombo()
{
	if (CanAttack())
	{
		attackAnimCounter++;
		PlayMontageAttack();
		actionState = EActionState::EAS_Attacking;
	}
}
/*
Montages animations implementations START
*/

void ABaseCharacter::PlayEquipMontage(FName sectionName)
{
	UAnimInstance* animInstance = GetMesh()->GetAnimInstance();
	if (animInstance && equipMontage)
	{
		animInstance->Montage_Play(equipMontage);
		animInstance->Montage_JumpToSection(sectionName, equipMontage);
	}
}

void ABaseCharacter::Die_Implementation()
{
	Super::Die_Implementation();

	actionState = EActionState::EAS_Dead;
	DisableMeshCollision();
}

/*
Montages animations implementations END
*/

void ABaseCharacter::AttackEnd()
{
	actionState = EActionState::EAS_Unoccupied;
}

void ABaseCharacter::DodgeEnd()
{
	Super::DodgeEnd();
	actionState = EActionState::EAS_Unoccupied;
}

void ABaseCharacter::EquipWeapon(AWeaponMelee* weapon)
{
	weapon->Equip(GetMesh(), FName("RightHandSocket"), this, this);
	overlappingItem = nullptr;
	equippedWeapon = weapon;
	if (equippedWeapon->GetWeaponArchetype() == EWeaponArchetype::WA_GreatSword) characterState = ECharacterState::ECS_EquippedTwoHandedWeapon;
	else characterState = ECharacterState::ECS_EquippedOneHandedWeapon;
}

bool ABaseCharacter::CanAttack()
{
	return actionState == EActionState::EAS_Unoccupied && characterState != ECharacterState::ECS_Unequipped;
}

bool ABaseCharacter::CanDisarm()
{
	return actionState == EActionState::EAS_Unoccupied && 
		characterState != ECharacterState::ECS_Unequipped;
}

bool ABaseCharacter::CanArm()
{
	return actionState == EActionState::EAS_Unoccupied &&
		characterState == ECharacterState::ECS_Unequipped &&
		equippedWeapon;
}

void ABaseCharacter::Disarm()
{
	UE_LOG(LogTemp, Warning, TEXT("CanDisarm"));
	PlayEquipMontage(FName("Unequip"));
	characterState = ECharacterState::ECS_Unequipped;
	actionState = EActionState::EAS_EquippingWeapon;
}

void ABaseCharacter::Arm()
{
	UE_LOG(LogTemp, Warning, TEXT("CanArm"));
	PlayEquipMontage(FName("Equip"));
	characterState = ECharacterState::ECS_EquippedOneHandedWeapon;
	actionState = EActionState::EAS_EquippingWeapon;
}

void ABaseCharacter::AttachWeaponToBack()
{
	if (equippedWeapon)
	{
		equippedWeapon->AttachMeshToSocket(GetMesh(), FName("SpineSocket"));
	}
}

void ABaseCharacter::AttachWeaponToHand()
{
	/*if (equippedWeapon)
	{
		equippedWeapon->AttachMeshToSocket(GetMesh(), FName("RightHandSocket"));
	}*/
	if (equippedWeapon)
	{
		if (characterState == ECharacterState::ECS_EquippedOneHandedWeapon)
		{
			equippedWeapon->AttachMeshToSocket(GetMesh(), FName("RightHandSocket"));
		}
		if (characterState == ECharacterState::ECS_EquippedTwoHandedWeapon)
		{
			equippedWeapon->AttachMeshToSocket(GetMesh(), FName("RightHandSocketGS"));
		}
	}
}

void ABaseCharacter::FinishedEquipping()
{
	actionState = EActionState::EAS_Unoccupied;
}

void ABaseCharacter::HitReactEnd()
{
	actionState = EActionState::EAS_Unoccupied;
}

void ABaseCharacter::Dodge()
{
	LOG("ABaseCharacter::Dodge");
	if (actionState != EActionState::EAS_Unoccupied && !HasStamina()) return;
	
	PlayDodgeMontage();
	actionState = EActionState::EAS_Dodging;

	if (attributes && playerOverlay)
	{
		attributes->UseStamina(attributes->GetDodgeCost());
		playerOverlay->SetStaminaBarPercent(attributes->GetStaminaPercent());
	}
}
bool ABaseCharacter::HasStamina()
{
	return attributes && attributes->GetStaminaPercent() > 0.f;
}
// Called every frame
void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Cyan, FString::FromInt(attackAnimCounter));
	}
	if (attributes && playerOverlay)
	{
		attributes->RegenStamina(DeltaTime);
		playerOverlay->SetStaminaBarPercent(attributes->GetStaminaPercent());
	}
}

// Called to bind functionality to input
void ABaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* enhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		enhancedInputComponent->BindAction(movementAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Move);
		enhancedInputComponent->BindAction(lookAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Look);
		enhancedInputComponent->BindAction(jumpAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Jump);
		enhancedInputComponent->BindAction(eKeyAction, ETriggerEvent::Triggered, this, &ABaseCharacter::EKeyPressed);
		enhancedInputComponent->BindAction(attackAction, ETriggerEvent::Triggered, this, &ABaseCharacter::Attack);
		//enhancedInputComponent->BindAction(attackAction, ETriggerEvent::Started, this, &ABaseCharacter::AttackCombo);
		enhancedInputComponent->BindAction(dodgeAction, ETriggerEvent::Started, this, &ABaseCharacter::Dodge);
	}

}

void ABaseCharacter::Jump()
{
	if (IsUnoccupied())
	{
		Super::Jump();
	}
	
}

bool ABaseCharacter::IsUnoccupied()
{
	return actionState == EActionState::EAS_Unoccupied;
}

void ABaseCharacter::GetHit_Implementation(const FVector& impactPoint, AActor* hitter)
{
	Super::GetHit_Implementation(impactPoint, hitter);
	
	SetWeaponCollisionEnabled(ECollisionEnabled::NoCollision);

	if (attributes && attributes->GethealthPercent() > 0.f)
	{
		actionState = EActionState::EAS_HitReaction;
	}
}

float ABaseCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	HandleDamage(DamageAmount);
	SetHUDHealth();
	return DamageAmount;
}

void ABaseCharacter::SetHUDHealth()
{
	if (playerOverlay && attributes)
	{
		playerOverlay->SetHealthBarPercent(attributes->GethealthPercent());
	}
}

void ABaseCharacter::SetOverlappingItem(AItem* item)
{
	overlappingItem = item;
}

void ABaseCharacter::AddSouls(ASoul* soul)
{
	if (attributes && playerOverlay)
	{
		attributes->AddSouls(soul->GetSouls());
		playerOverlay->SetSouls(attributes->GetSouls());
		
	}
}

void ABaseCharacter::AddGold(ATreasure* treasure)
{
	if (attributes && playerOverlay)
	{
		attributes->AddGold(treasure->GetGold());
		playerOverlay->SetGold(attributes->GetGold());
	}
}


