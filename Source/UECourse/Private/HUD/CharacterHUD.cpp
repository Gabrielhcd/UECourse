// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/CharacterHUD.h"
#include "HUD/PlayerOverlay.h"

void ACharacterHUD::BeginPlay()
{
	Super::BeginPlay();

	UWorld* world = GetWorld();
	if (world)
	{
		APlayerController* playerController = world->GetFirstPlayerController();
		if (playerController && PlayerOverlayClass)
		{
			playerOverlay = CreateWidget<UPlayerOverlay>(playerController, PlayerOverlayClass);
			playerOverlay->AddToViewport();
		}
	}

	
}
