// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_CheckPlayerGaze.h"
#include "AIController.h"
#include "EnemyBase.h"

UBTService_CheckPlayerGaze::UBTService_CheckPlayerGaze()
{
	NodeName = "Check Player Gaze";
	bNotifyTick = false;
	bNotifyBecomeRelevant = true;
	bNotifyCeaseRelevant = true;
}

void UBTService_CheckPlayerGaze::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	
	if (!AIController)
	{
		AIController = OwnerComp.GetAIOwner();
	}
	if (!ensureAlwaysMsgf(AIController, TEXT("Failed To Get AI Controller In Check Player Gaze"))) return;
	
	if (!Enemy)
	{
		Enemy = Cast<AEnemyBase>(AIController->GetPawn());
	}
	if (!ensureAlwaysMsgf(Enemy, TEXT("Failed To Get Enemy In Check Player Gaze"))) return;
	
	Enemy->SetVision(true);
}


void UBTService_CheckPlayerGaze::OnCeaseRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnCeaseRelevant(OwnerComp, NodeMemory);
	
	if (!AIController)
	{
		AIController = OwnerComp.GetAIOwner();
	}
	if (!ensureAlwaysMsgf(AIController, TEXT("Failed To Get AI Controller In Check Player Gaze"))) return;
	
	if (!Enemy)
	{
		Enemy = Cast<AEnemyBase>(AIController->GetPawn());
	}
	if (!ensureAlwaysMsgf(Enemy, TEXT("Failed To Get Enemy In Check Player Gaze"))) return;
	
	Enemy->SetVision(false);
}