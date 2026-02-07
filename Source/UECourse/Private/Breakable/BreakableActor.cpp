// Fill out your copyright notice in the Description page of Project Settings.


#include "Breakable/BreakableActor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Items/Treasure.h"
#include "Components/CapsuleComponent.h"

// Sets default values
ABreakableActor::ABreakableActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	geometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));
	SetRootComponent(geometryCollection);
	geometryCollection->SetGenerateOverlapEvents(true);
	geometryCollection->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);
	geometryCollection->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	geometryCollection->SetNotifyBreaks(true);

	capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	capsule->SetupAttachment(GetRootComponent());
	capsule->SetCollisionResponseToAllChannels(ECR_Ignore);
	capsule->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
}

// Called when the game starts or when spawned
void ABreakableActor::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ABreakableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABreakableActor::GetHit_Implementation(const FVector& impactPoint, AActor* hitter)
{
	if (bBroken) return;
	bBroken = true;
	UWorld* world = GetWorld();
	if (world && !treasureClasses.IsEmpty())
	{
		FVector location = GetActorLocation();
		location.Z += 75.f;

		const int32 itemRandomSelectionIndex = FMath::RandRange(0, treasureClasses.Num() - 1);
		world->SpawnActor<ATreasure>(treasureClasses[itemRandomSelectionIndex], location, GetActorRotation());
	}
}

