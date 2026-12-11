// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "PuzzleInteractables.generated.h"

class UQuestComponent;
enum class ERandomEvent : uint8;

/**
 * 
 */
UCLASS()
class APuzzleInteractables : public AInteractableBase
{
	GENERATED_BODY()
	
public:
	APuzzleInteractables();
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UQuestComponent> QuestComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCameraComponent> MainCamera;
	
	UPROPERTY()
	TObjectPtr<AHorrorGamePlayerController> PC;
	
	UFUNCTION()
	virtual void OnQuestStarted(const FGameplayTag& QuestTag) {}

private:
	UPROPERTY()
	TObjectPtr<ACharacter> CachedPlayer;

public:
	UFUNCTION()
	virtual void ExitFromInteractable();
	virtual void Interactable_Implementation(AActor* InteractActor) override;
};
