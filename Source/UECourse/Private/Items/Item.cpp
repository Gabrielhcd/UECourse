// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Item.h"
#include "Components/SphereComponent.h"
#include "UECourse/DebugMacros.h"
#include "Interfaces/PickUpInterface.h"
#include "NiagaraComponent.h"
#include <NiagaraFunctionLibrary.h>
#include "Kismet/GameplayStatics.h"

#define THIRTY 30


// Sets default values
AItem::AItem() : Amplitude(0.25f), TimeConstant(5.f)
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMeshComponent"));
	ItemMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RootComponent = ItemMesh;

	sphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	sphereComponent->SetupAttachment(GetRootComponent());

	itemEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Embers"));
	itemEffect->SetupAttachment(GetRootComponent());

}

// Called when the game starts or when spawned
void AItem::BeginPlay()
{
	Super::BeginPlay();

	sphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AItem::OnSphereOverlap);
	sphereComponent->OnComponentEndOverlap.AddDynamic(this, &AItem::OnSphereEndOverlap);

	/*UWorld* World = GetWorld();
	
	
	UE_LOG(LogTemp, Warning, TEXT("Avg of 1 & 3: %d"), Avg<int32>(1, 3));
	UE_LOG(LogTemp, Warning, TEXT("Avg of 1 & 3: %f"), Avg<float>(1, 3));

	SetActorLocation(FVector(-8700.f, 22520.f, 160.f));
	SetActorRotation(FRotator(0.f, 45.f, 0.f));
	FVector Location = GetActorLocation();
	FVector forwardResultVector = GetActorForwardVector();

	DRAW_SPHERE(Location);
	DRAW_LINE(Location, Location + forwardResultVector * 100.f);
	DRAW_POINT(Location + forwardResultVector * 100.f);
	DRAW_VECTOR(Location, Location + forwardResultVector * 100.f);*/
}

float AItem::TransformSin()
{
	return Amplitude * FMath::Sin(RunningTime * TimeConstant);
}

float AItem::TransformCos()
{
	return Amplitude * FMath::Cos(RunningTime * TimeConstant);
}

void AItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, 
							int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	IPickUpInterface* pickUpInterface = Cast<IPickUpInterface>(OtherActor);
	if (pickUpInterface)
	{
		pickUpInterface->SetOverlappingItem(this);
	}
}

void AItem::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	/*const FString otherActorName = "OnSphereEndOverlap" + OtherActor->GetName();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(3, 30.f, FColor::Cyan, otherActorName);
	}*/
	IPickUpInterface* pickUpInterface = Cast<IPickUpInterface>(OtherActor);
	if (pickUpInterface)
	{
		pickUpInterface->SetOverlappingItem(nullptr);
	}
}

void AItem::SpawnPickUpSystem()
{
	if (pickUpEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, pickUpEffect, GetActorLocation());
	}
}

void AItem::SpawnPickUpSound()
{
	if (pickUpSound)
	{
		UGameplayStatics::SpawnSoundAtLocation(this, pickUpSound, GetActorLocation());
	}
}

// Called every frame
void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	/*float movementRate = 50.f;
	float rotationRate = 45.f;
	AddActorWorldOffset(FVector(movementRate * DeltaTime, 0.f, 0.f));
	AddActorWorldRotation(FRotator(0.f, rotationRate * DeltaTime, 0.f));*/

	/*FVector DefaultPawnLocation = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
	FString locationString = DefaultPawnLocation.ToString();
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 60.f, FColor::Cyan, locationString);
	}*/

	RunningTime += DeltaTime;

	/*float DeltaZ = Amplitude * FMath::Sin(RunningTime * TimeConstant);

	AddActorWorldOffset(FVector(0.f, 0.f, DeltaZ));

	DRAW_SPHERE_SINGLE_FRAME(GetActorLocation());
	DRAW_VECTOR_SINGLE_FRAME(GetActorLocation(), GetActorLocation() + GetActorForwardVector() * 100.f);*/
}

