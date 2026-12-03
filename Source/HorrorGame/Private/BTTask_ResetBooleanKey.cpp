// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_ResetBooleanKey.h"

#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBTTask_ResetBooleanKey::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (!BBComp)
	{
		BBComp = OwnerComp.GetBlackboardComponent();
	}
	if (!BBComp) return EBTNodeResult::Failed;
	
	BBComp->SetValueAsBool(SpottedBoolKey.SelectedKeyName, false);
	BBComp->SetValueAsBool(SneakedBoolKey.SelectedKeyName, false);
	return EBTNodeResult::Succeeded;
}
