// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlueprintBase.h"
#include "BTTask_ResetBooleanKey.generated.h"

/**
 * 
 */
UCLASS()
class HORRORGAME_API UBTTask_ResetBooleanKey : public UBTTask_BlueprintBase
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector SpottedBoolKey;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector SneakedBoolKey;
	
private:
	UPROPERTY()
	TObjectPtr<UBlackboardComponent> BBComp;
	
public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
