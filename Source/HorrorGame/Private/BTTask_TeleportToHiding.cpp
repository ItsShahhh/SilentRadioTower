// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_TeleportToHiding.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"

EBTNodeResult::Type UBTTask_TeleportToHiding::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ACharacter* Character = Player.Get();
	
	if (!IsValid(Character))
	{
		Character = UGameplayStatics::GetPlayerCharacter(this, 0);
		Player = Character;
	}
	if (!IsValid(Character)) return EBTNodeResult::Failed;
	
	if (!AIController)
	{
		AIController = OwnerComp.GetAIOwner();
	}
	if (!AIController) return EBTNodeResult::Failed;
	
	if (!Pawn)
	{
		Pawn = AIController->GetPawn();
	}
	if (!Pawn) return EBTNodeResult::Failed;
	
	if (!BBComp)
	{
		BBComp = OwnerComp.GetBlackboardComponent();
	}
	if (!BBComp) return EBTNodeResult::Failed;

	
	const FVector PlayerLoc = Character->GetActorLocation();
	const FRotator TurnToPlayer = UKismetMathLibrary::FindLookAtRotation(Pawn->GetActorLocation(), PlayerLoc);
	const float YawRot = TurnToPlayer.Yaw;
	
	Pawn->SetActorLocation(BBComp->GetValueAsVector(HidingLocationKey.SelectedKeyName));
	Pawn->SetActorRotation(FRotator(0.0, YawRot, 0.0));
	return EBTNodeResult::Succeeded;
}
