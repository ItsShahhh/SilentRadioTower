// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_UpdateHidingLocation.h"
#include "AIController.h"
#include "Engine/TargetPoint.h"
#include "EngineUtils.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

UBTService_UpdateHidingLocation::UBTService_UpdateHidingLocation()
{
	NodeName = "Update Hiding Location";
	bNotifyTick = false;
	bNotifyBecomeRelevant = true;
}

void UBTService_UpdateHidingLocation::OnBecomeRelevant(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::OnBecomeRelevant(OwnerComp, NodeMemory);
	
	ACharacter* Character = Player.Get();
	
	if (!IsValid(Character))
	{
		Character = UGameplayStatics::GetPlayerCharacter(this, 0);
		Player = Character;
	}
	if (!IsValid(Character)) return;
	
	if (!AIController)
	{
		AIController = OwnerComp.GetAIOwner();
	}
	if (!AIController) return;
	
	if (!Pawn)
	{
		Pawn = AIController->GetPawn();
	}
	if (!Pawn) return;
	
	if (!BBComp)
	{
		BBComp = OwnerComp.GetBlackboardComponent();
	}
	if (!BBComp) return;
	
	if (HidingTargetPoints.IsEmpty())
	{
		for (TActorIterator<ATargetPoint> It(OwnerComp.GetWorld()); It; ++It)
		{
			HidingTargetPoints.Add(*It);
		}
	}
	
	FVector ActorLoc = FVector::ZeroVector;
	
	switch (HidingType)
	{
	case EHidingType::TeleportToHidingLocation:
		
		ActorLoc = Character->GetActorLocation();
		break;
		
	case EHidingType::FindingHidingLocation:
		
		ActorLoc = Pawn->GetActorLocation();
		break;
	}
	
	float ClosestDist = MAX_FLT;
		
	for (const TWeakObjectPtr<ATargetPoint>& WeakHiding : HidingTargetPoints)
	{
		const ATargetPoint* HidingLocation = WeakHiding.Get();  
		if (!IsValid(HidingLocation)) continue;
		
		const FVector HidingLoc = HidingLocation->GetActorLocation();
		const float CurrentDis = FVector::Dist(ActorLoc, HidingLoc);
			
		if (CurrentDis < ClosestDist)
		{
			ClosestDist = CurrentDis;
			BBComp->SetValueAsVector(HidingLocationKey.SelectedKeyName, HidingLoc);
		}
	}
}