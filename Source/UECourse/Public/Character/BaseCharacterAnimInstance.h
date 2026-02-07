// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CharacterTypes.h"
#include "BaseCharacterAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class UECOURSE_API UBaseCharacterAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float deltaTime) override;

	UPROPERTY(BlueprintReadOnly)
	class ABaseCharacter* baseCharacter;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	class UCharacterMovementComponent* baseCharacterMovement;
	
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float groundSpeed;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool isFalling;

	UPROPERTY(BlueprintReadOnly, Category = "Movement | Character State")
	ECharacterState characterState;

	UPROPERTY(BlueprintReadOnly, Category = "Movement | Action State")
	EActionState actionState;

	UPROPERTY(BlueprintReadOnly, Category = "Movement | Action State")
	TEnumAsByte<EDeathPose> deathPose;
};
