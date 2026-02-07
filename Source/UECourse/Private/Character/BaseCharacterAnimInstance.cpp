// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/BaseCharacterAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Character/BaseCharacter.h"

void UBaseCharacterAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	baseCharacter = Cast<ABaseCharacter>(TryGetPawnOwner());
	if (baseCharacter)
	{
		baseCharacterMovement = baseCharacter->GetCharacterMovement();
	}
	
}

void UBaseCharacterAnimInstance::NativeUpdateAnimation(float deltaTime)
{
	Super::NativeUpdateAnimation(deltaTime);

	if (baseCharacterMovement)
	{
		groundSpeed = UKismetMathLibrary::VSizeXY(baseCharacterMovement->Velocity);
		isFalling = baseCharacterMovement->IsFalling();
		characterState = baseCharacter->GetCharacterState();
		actionState = baseCharacter->GetActionState();
		deathPose = baseCharacter->GetDeathPose();
	}
}
