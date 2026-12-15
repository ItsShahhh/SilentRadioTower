// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_SetPlayerState.generated.h"

class AEnemyBase;
/**
 * 
 */

UENUM()
enum class ESpeedState : uint8 
{
	Crouch UMETA(DisplayName = "Crouch"),
	Running UMETA(DisplayName = "Running"),
};

UCLASS()
class HORRORGAME_API UBTService_SetPlayerState : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UBTService_SetPlayerState();
	
private:
	UPROPERTY()
	TObjectPtr<AAIController> AIController;
	UPROPERTY()
	TObjectPtr<AEnemyBase> Enemy;
	
protected:
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	UPROPERTY(EditAnywhere)
	ESpeedState SpeedState;
};
