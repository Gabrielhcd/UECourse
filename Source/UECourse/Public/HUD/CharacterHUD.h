// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "CharacterHUD.generated.h"

class UPlayerOverlay;

/**
 * 
 */
UCLASS()
class UECOURSE_API ACharacterHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Player")
	TSubclassOf<UPlayerOverlay> PlayerOverlayClass;

	UPROPERTY()
	UPlayerOverlay* playerOverlay;

public:
	FORCEINLINE UPlayerOverlay* GetPlayerOverlay() const { return playerOverlay; }
};
