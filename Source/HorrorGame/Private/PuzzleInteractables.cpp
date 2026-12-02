// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzleInteractables.h"

#include "HorrorGamePlayerController.h"
#include "WorldSystem.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

APuzzleInteractables::APuzzleInteractables()
{
	MainCamera = CreateDefaultSubobject<UCameraComponent>("MainCamera");
	MainCamera->SetupAttachment(RootComponent);
}

void APuzzleInteractables::BeginPlay()
{
	Super::BeginPlay();
	
	PC = Cast<AHorrorGamePlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if (!ensureAlwaysMsgf(PC, TEXT("Failed To Get Player Controller In Interactable Base"))) return;
	
	CachedPlayer = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!ensureAlwaysMsgf(CachedPlayer, TEXT("Failed To Get Player Controller In Interactable Base"))) return;
	
	WorldSystem = GetWorld()->GetSubsystem<UWorldSystem>();
	if (!ensureAlwaysMsgf(WorldSystem, TEXT("Failed To Get World System In Interactable Base"))) return;
	
	if (bHasRandomEvent)
	{
		WorldSystem->OnUpdateRandomEvent.AddDynamic(this, &APuzzleInteractables::HandleEvent);
	}
	
	WorldSystem->OnToggleDisrupt.AddDynamic(this, &APuzzleInteractables::ToggleDisrupt);
}

void APuzzleInteractables::Interactable_Implementation(AActor* InteractActor)
{
	CachedPlayer->SetActorHiddenInGame(true);
	PC->InteractingMode(this);
}

void APuzzleInteractables::ExitFromInteractable()
{
	CachedPlayer->SetActorHiddenInGame(false);
	PC->UnInteractingMode();
}

void APuzzleInteractables::HandleEvent(const ERandomEvent SelEvent)
{
	if (PC->CheckInteracting())
	{
		ExitFromInteractable();
	}
	
	OnRandomEventStarted(SelEvent);
}

void APuzzleInteractables::ToggleDisrupt(const bool ToggleDisrupt)
{
	bIsDisrupted = ToggleDisrupt;
}
