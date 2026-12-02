// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Services/BTService_BlackboardBase.h"
#include "BTService_CheckPlayerGaze.generated.h"

class AEnemyBase;
/**
 * 
 */
UCLASS()
class HORRORGAME_API UBTService_CheckPlayerGaze : public UBTService_BlackboardBase
{
	GENERATED_BODY()
	
public:
	UBTService_CheckPlayerGaze();
	
protected:
	virtual void OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
	UPROPERTY(EditAnywhere)
	FBlackboardKeySelector BoolKey;
	
private:
	bool bLastValue = false;
	
	UPROPERTY()
	TObjectPtr<AAIController> AIC;
	UPROPERTY()
	TObjectPtr<AEnemyBase> Enemy;

};
