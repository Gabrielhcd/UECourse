// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Soul.h"
#include <Interfaces/PickUpInterface.h>
#include "Kismet/KismetSystemLibrary.h"

ASoul::ASoul()
{
	souls = 10;
}

void ASoul::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const double locationZ = GetActorLocation().Z;
	if (locationZ > desiredZSoulSpawned)
	{
		const FVector deltaLocation = FVector(0.f, 0.f, driftRate * DeltaTime);
		AddActorWorldOffset(deltaLocation);
	}
}

void ASoul::BeginPlay()
{
	Super::BeginPlay();

	const FVector start = GetActorLocation();
	const FVector end = start - FVector(0.f, 0.f, 2000.f);

	TArray<TEnumAsByte<EObjectTypeQuery>> objectTypes;
	objectTypes.Add(EObjectTypeQuery::ObjectTypeQuery1);

	TArray<AActor*> actorsToIgnore;
	actorsToIgnore.Add(GetOwner());

	FHitResult hitResult;

	UKismetSystemLibrary::LineTraceSingleForObjects(this, start, end, objectTypes, false, actorsToIgnore, EDrawDebugTrace::ForDuration, hitResult, true);

	desiredZSoulSpawned = hitResult.ImpactPoint.Z + 50.f;
}

void ASoul::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	IPickUpInterface* pickUpInterface = Cast<IPickUpInterface>(OtherActor);
	if (pickUpInterface)
	{
		pickUpInterface->AddSouls(this);

		SpawnPickUpSystem();
		SpawnPickUpSound();

		Destroy();
	}
	
}
