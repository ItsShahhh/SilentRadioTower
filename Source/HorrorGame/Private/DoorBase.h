// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InteractableBase.h"
#include "DoorBase.generated.h"

class UBoxComponent;
class UQuestComponent;

UENUM()
enum class EDoorType : uint8 
{
	RightDoor UMETA(DisplayName = "RightDoor"),
	LeftDoor UMETA(DisplayName = "LeftDoor"),
};

UCLASS()
class HORRORGAME_API ADoorBase : public AInteractableBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoorBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UQuestComponent> QuestComponent;
	
	UPROPERTY(EditDefaultsOnly)
	float DoorRotSpeed = 5.0f;
	
	UPROPERTY(EditAnywhere)
	EDoorType DoorType;
	
private:
	FRotator TargetDoorRot;
	FRotator CurrentDoorRot;
	FRotator CloseDoorRot;
	
	bool bDoorOpen = false;
	
	void OpenDoor(const AActor* InteractActor);

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void Interactable_Implementation(AActor* InteractActor) override;
};
