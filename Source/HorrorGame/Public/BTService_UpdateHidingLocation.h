// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_UpdateHidingLocation.generated.h"

class ATargetPoint;

UENUM()
enum class EHidingType : uint8
{
	TeleportToHidingLocation UMETA(DisplayName = "TeleportHidingLocation"),
	FindingHidingLocation UMETA(DisplayName = "FindingHidingLocation"),
};

/**
 * 
 */
UCLASS()
class HORRORGAME_API UBTService_UpdateHidingLocation : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UBTService_UpdateHidingLocation();
	
protected:
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector HidingLocationKey;
	
	UPROPERTY(EditAnywhere)
	EHidingType HidingType;
	
private:
	UPROPERTY()
	TArray<TWeakObjectPtr<ATargetPoint>> HidingTargetPoints;
	UPROPERTY()
	TObjectPtr<UBlackboardComponent> BBComp;
	UPROPERTY()
	TObjectPtr<APawn> Pawn;
	UPROPERTY()
	TObjectPtr<AAIController> AIController;
	UPROPERTY()
	TWeakObjectPtr<ACharacter> Player;
};
