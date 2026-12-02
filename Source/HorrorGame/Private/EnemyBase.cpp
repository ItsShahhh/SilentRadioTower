// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBase.h"
#include "AIController.h"
#include "WorldSystem.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEnemyBase::AEnemyBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	
	Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!ensureMsgf(Player, TEXT("Failed To Get Player Character In EnemyBase"))) return;
	
	AIController = Cast<AAIController>(GetController());
	if (!ensureMsgf(AIController,TEXT("Failed To Get AI Controller In EnemyBase"))) return;
	
	BBComp = AIController->GetBlackboardComponent(); 
	if (!ensureMsgf(BBComp,TEXT("Failed To Get BlackBoard In EnemyBase"))) return;
	bVision = BBComp->GetValueAsBool("bIsSneaked");
}

// Called every frame
void AEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bVision)
	{
		const FVector EnemLoc = GetActorLocation();
		const FVector PlayerLoc = Player->GetActorLocation();
			
		const FVector DirArrow = ( EnemLoc - PlayerLoc ).GetSafeNormal(); 
			
		const float Dot = FVector::DotProduct(Player->GetActorForwardVector(), DirArrow);
		GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Red, FString::Printf(TEXT("%f"), Dot));

		if (Dot > 0.7f)
		{
			BBComp->SetValueAsBool("bIsSpotted", true);
		}
	}
}

// Called to bind functionality to input
void AEnemyBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AEnemyBase::SetVision(const bool NewValue)
{
	bVision = NewValue;
}
