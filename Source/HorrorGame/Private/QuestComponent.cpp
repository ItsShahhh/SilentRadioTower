// Fill out your copyright notice in the Description page of Project Settings.


#include "QuestComponent.h"
#include "QuestSubSystem.h"
#include "Engine/AssetManager.h"

// Sets default values for this component's properties
UQuestComponent::UQuestComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Called when the game starts
void UQuestComponent::BeginPlay()
{
	Super::BeginPlay();

	QuestSubSystem = GetWorld()->GetGameInstance()->GetSubsystem<UQuestSubSystem>();
	if (!ensureMsgf(QuestSubSystem, TEXT("Failed To Get Quest Subsytem In Quest Component"))) return;
	
	if (bLoadQuestMesh)
	{
		QuestSubSystem->OnQuestStarted.AddDynamic(this, &UQuestComponent::QuestPreLoad);
	}
}

// Called every frame
void UQuestComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UQuestComponent::CompletedQuest() const
{
	if (!ensureAlwaysMsgf(CompletedQuestTag.IsValid(), TEXT("Forgot To Set Completed Quest Tag In Quest Component"))) return;
	
	QuestSubSystem->CompletedQuest(CompletedQuestTag);
}

bool UQuestComponent::RequiredQuest() const
{
	if (!ensureAlwaysMsgf(RequiredQuestTag.IsValid(), TEXT("Forgot To Set Request Quest Tag In Quest Component"))) return false;
	
	if (QuestSubSystem->FinishedQuestTag.HasTag(RequiredQuestTag))
	{
		return true;
	}
	
	//Start Quest For Actor That Need To Be Interact
	QuestSubSystem->StartQuest(RequiredQuestTag);
	
	return false;
}

//Quest Preload Broadcast Is Only When Started Quest Is Getting Called Inside Quest Subsystem
void UQuestComponent::QuestPreLoad(const FGameplayTag& QuestTag)
{
	// Check If The Required Quest Tag Is The Same As The Load Quest Tag
	if (LoadQuestTag.MatchesTag(QuestTag))
	{
		UAssetManager::GetStreamableManager().RequestAsyncLoad(QuestMesh.ToSoftObjectPath(), FStreamableDelegate::CreateUObject(this, &UQuestComponent::QuestLoad));
	}
}

void UQuestComponent::QuestLoad() const
{
	UStaticMesh* Mesh = QuestMesh.Get();
	if (!ensureAlwaysMsgf(Mesh, TEXT("Failed To Get Mesh In Quest Component"))) return;
	
	//Find Static Mesh Component For Current Attach Quest Component Actor To Set The Static Mesh 
	UStaticMeshComponent* MeshComp = GetOwner()->FindComponentByClass<UStaticMeshComponent>();
	if (!ensureAlwaysMsgf(MeshComp, TEXT("Failed To Get Mesh In Quest Component"))) return;
	
	MeshComp->SetStaticMesh(Mesh);
}
