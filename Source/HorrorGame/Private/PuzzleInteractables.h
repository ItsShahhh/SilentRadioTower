// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "PuzzleInteractables.generated.h"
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
	TObjectPtr<UCameraComponent> MainCamera;
	
	UPROPERTY()
	TObjectPtr<UWorldSystem> WorldSystem;
	UPROPERTY()
	TObjectPtr<AHorrorGamePlayerController> PC;
	
	UPROPERTY(VisibleAnywhere)
	bool bIsDisrupted = false;
	UPROPERTY(EditDefaultsOnly)
	bool bHasRandomEvent = false;

private:
	UPROPERTY()
	TObjectPtr<ACharacter> CachedPlayer;
	
	
	UFUNCTION()
	void HandleEvent(const ERandomEvent SelEvent);
	
public:
	UFUNCTION()
	void ToggleDisrupt(const bool ToggleDisrupt);
	UFUNCTION()
	virtual void ExitFromInteractable();
	virtual void Interactable_Implementation(AActor* InteractActor) override;
	virtual void OnRandomEventStarted(const ERandomEvent SelEvent) {}
};
