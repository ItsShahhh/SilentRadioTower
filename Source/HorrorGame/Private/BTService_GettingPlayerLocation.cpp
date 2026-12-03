// Fill out your copyright notice in the Description page of Project Settings.


#include "BTService_GettingPlayerLocation.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

void UBTService_GettingPlayerLocation::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
                                                float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();
	if (!BBComp) return;
	
	ACharacter* Player = Character.Get();
	
	//If Player Still Null That Mean Player Doesn't Get Anything
	//So It Will Set It Saved Weak Pointer and Get() Again For Player
	if (!Player)
	{
		Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
		Character = Player;
	}
	
	if (!IsValid(Player)) return; 
	
	BBComp->SetValueAsVector(PlayerLocationKey.SelectedKeyName, Character->GetActorLocation());
}
