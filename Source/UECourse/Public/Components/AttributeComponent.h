// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UECOURSE_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAttributeComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void RegenStamina(float DeltaTime);
	//Getters and Setters
		//Health
	void ReceiveDamage(float Damage);
	void UseStamina(float staminaCost);
	float GethealthPercent();
	float GetStaminaPercent();
	bool IsAlive();

	void AddSouls(int32 numberOfSouls);
	void AddGold(int amountOfGold);

	FORCEINLINE int32 GetGold() const { return gold; }
	FORCEINLINE int32 GetSouls() const { return souls; }
	FORCEINLINE float GetDodgeCost() const { return dodgeCost; }
	FORCEINLINE float GetStamina() const { return stamina; }
private:
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float health;
	
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float maxHealth;

	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float stamina;

	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float maxStamina;

	UPROPERTY(VisibleAnywhere, Category = "Actor Attributes")
	int32 gold;

	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	int32 souls;

	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float dodgeCost = 10.f;

	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float staminaRegenRate = 8.f;
};
