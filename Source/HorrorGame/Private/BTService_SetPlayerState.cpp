// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_SetPlayerState.h"

#include "AIController.h"
#include "EnemyBase.h"
#include "GameFramework/CharacterMovementComponent.h"

UBTService_SetPlayerState::UBTService_SetPlayerState()
{
	NodeName = "Set Player State";
	bNotifyTick = false;
	bNotifyBecomeRelevant = true;
}

void UBTService_SetPlayerState::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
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
	
	
	float SetSpeedState = 0.0f;

	switch (SpeedState) 
	{
	case ESpeedState::Crouch:
		
		SetSpeedState = 100.0f;
		Enemy->GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, -20.0f));
		break;
		
	case ESpeedState::Running:
		
		Enemy->GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, 20.0f));
		SetSpeedState = 500.0f;
		break;
		
	default:
		break;
	}
	
	Enemy->GetCharacterMovement()->MaxWalkSpeed = SetSpeedState;
}
