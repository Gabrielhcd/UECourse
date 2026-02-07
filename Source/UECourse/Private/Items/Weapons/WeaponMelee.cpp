// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Weapons/WeaponMelee.h"
#include "Components/SphereComponent.h"
#include "Character/BaseCharacter.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interfaces/HitInterface.h"
#include "Kismet/GameplayStatics.h"

AWeaponMelee::AWeaponMelee()
{
	weaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponBox"));
	weaponBox->SetupAttachment(GetRootComponent());
	weaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	weaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);//sets all collisions to overlap
	weaponBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECR_Ignore);

	boxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("BoxTraceStart"));
	boxTraceStart->SetupAttachment(GetRootComponent());
	boxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("boxTraceEnd"));
	boxTraceEnd->SetupAttachment(GetRootComponent());
}

void AWeaponMelee::BeginPlay()
{
	Super::BeginPlay();

	weaponBox->OnComponentBeginOverlap.AddDynamic(this, &AWeaponMelee::OnBoxOverlap);
}


void AWeaponMelee::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ActorIsSameType(OtherActor)) return;
	FHitResult boxHit;
	BoxTrace(boxHit);

	if (boxHit.GetActor())
	{
		if (ActorIsSameType(boxHit.GetActor())) return;
		UGameplayStatics::ApplyDamage(boxHit.GetActor(), damage, GetInstigator()->GetController(), this, UDamageType::StaticClass());

		ExecuteGetHit(boxHit);
		CreateFields(boxHit.ImpactPoint);
	}
	
}

bool AWeaponMelee::ActorIsSameType(AActor* OtherActor)
{
	return GetOwner()->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy"));
}

void AWeaponMelee::ExecuteGetHit(FHitResult& boxHit)
{
	IHitInterface* hitInterface = Cast<IHitInterface>(boxHit.GetActor());
	if (hitInterface)
	{
		//hitInterface->GetHit(boxHit.ImpactPoint);
		hitInterface->Execute_GetHit(boxHit.GetActor(), boxHit.ImpactPoint, GetOwner());
	}
}

void AWeaponMelee::Equip(USceneComponent* inParent, FName inSocketName, AActor* newOwner, APawn* newInstigator)
{
	SetOwner(newOwner);
	SetInstigator(newInstigator);
	AttachMeshToSocket(inParent, inSocketName);
	itemState = EItemState::EIS_Equipped;
	DisableSphereCollision();
}

void AWeaponMelee::DisableSphereCollision()
{
	if (sphereComponent)
	{
		sphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeaponMelee::AttachMeshToSocket(USceneComponent* inParent, const FName& inSocketName)
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(inParent, TransformRules, inSocketName);
}

EWeaponStyle AWeaponMelee::EquipByType(USceneComponent* inParent)
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(inParent, TransformRules, "WeaponSocket");
	return EWeaponStyle::WS_OneHandedWeapon;
}

void AWeaponMelee::BoxTrace(FHitResult& boxHit)
{
	const FVector start = boxTraceStart->GetComponentLocation();
	const FVector end = boxTraceEnd->GetComponentLocation();

	TArray<AActor*> actorsToIgnore;
	actorsToIgnore.Add(this);
	actorsToIgnore.Add(GetOwner());

	for (AActor* actor : ignoreActors)
	{
		actorsToIgnore.AddUnique(actor);
	}

	UKismetSystemLibrary::BoxTraceSingle(this, start, end, boxTraceExtent, boxTraceStart->GetComponentRotation(),
		ETraceTypeQuery::TraceTypeQuery1, false, actorsToIgnore, bShowBoxDebug? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		boxHit, true);
	ignoreActors.AddUnique(boxHit.GetActor());
}
