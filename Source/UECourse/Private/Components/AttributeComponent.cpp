// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/AttributeComponent.h"
#include "UECourse/DebugMacros.h"

// Sets default values for this component's properties
UAttributeComponent::UAttributeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	// ...
}

void UAttributeComponent::RegenStamina(float DeltaTime)
{
	stamina = FMath::Clamp(stamina + staminaRegenRate * DeltaTime, 0.f, maxStamina);
}

void UAttributeComponent::ReceiveDamage(float Damage)
{
	health = FMath::Clamp(health - Damage, 0.f, maxHealth);
	if (health == 0.f)
	{

	}
}

void UAttributeComponent::UseStamina(float staminaCost) 
{
	LOG("UAttributeComponent::UseStamina");
	stamina = FMath::Clamp(stamina - staminaCost, 0.f, maxStamina);
}

float UAttributeComponent::GethealthPercent()
{
	return health/maxHealth;
}

float UAttributeComponent::GetStaminaPercent()
{
	return stamina / maxStamina;
}

bool UAttributeComponent::IsAlive()
{
	return health > 0.f;
}

void UAttributeComponent::AddSouls(int32 numberOfSouls)
{
	souls += numberOfSouls;
}

void UAttributeComponent::AddGold(int amountOfGold)
{
	gold += amountOfGold;
}

