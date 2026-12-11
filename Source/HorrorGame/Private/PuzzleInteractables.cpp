// Fill out your copyright notice in the Description page of Project Settings.


#include "PuzzleInteractables.h"
#include "HorrorGamePlayerController.h"
#include "QuestComponent.h"
#include "QuestSubSystem.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

APuzzleInteractables::APuzzleInteractables()
{
	MainCamera = CreateDefaultSubobject<UCameraComponent>("MainCamera");
	MainCamera->SetupAttachment(RootComponent);
	
	QuestComp = CreateDefaultSubobject<UQuestComponent>("QuestComp");
}

void APuzzleInteractables::BeginPlay()
{
	Super::BeginPlay();
	
	UQuestSubSystem* QuestSubSystem = GetWorld()->GetGameInstance()->GetSubsystem<UQuestSubSystem>();
	if (!ensureAlwaysMsgf(QuestSubSystem, TEXT("Failed To Get Quest SubSystem In Interactable Base"))) return;
	QuestSubSystem->OnQuestStarted.AddDynamic(this, &APuzzleInteractables::OnQuestStarted);
	
	
	PC = Cast<AHorrorGamePlayerController>(UGameplayStatics::GetPlayerController(this, 0));
	if (!ensureAlwaysMsgf(PC, TEXT("Failed To Get Player Controller In Interactable Base"))) return;
	
	CachedPlayer = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!ensureAlwaysMsgf(CachedPlayer, TEXT("Failed To Get Player Controller In Interactable Base"))) return;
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
