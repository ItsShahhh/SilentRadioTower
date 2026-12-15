// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "QuestComponent.generated.h"

struct FStreamableHandle;
class UQuestSubSystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLoadQuest, UStaticMesh*, Mesh);


UENUM()
enum class EQuestType : uint8
{
	RequiredQuest UMETA(DisplayName = "Required Quest"),
	CompletedQuest UMETA(DisplayName = "Completed Quest"),
};


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class HORRORGAME_API UQuestComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UQuestComponent();

private:
	UPROPERTY()
	TObjectPtr<UQuestSubSystem>QuestSubSystem;
	
protected:
	UPROPERTY(EditDefaultsOnly)
	bool bLoadQuestMesh = false;
	
	UPROPERTY(EditDefaultsOnly, meta = (EditCondition = "bLoadQuestMesh", EditConditionHides))
	TSoftObjectPtr<UStaticMesh> QuestMesh;
	
	UFUNCTION()
	void QuestPreLoad(const FGameplayTag& QuestTag);
	void QuestLoad() const;

public:
	//Required Quest Can Be Paired With Completed Quest.
	//Completed Quest Can't Be Paired With Required Quest.
	UPROPERTY(EditDefaultsOnly)
	EQuestType QuestType;
	
	UPROPERTY(EditAnywhere, meta = (EditCondition = "QuestType == EQuestType::RequiredQuest", EditConditionHides))
	FGameplayTag RequiredQuestTag;
	
	UPROPERTY(EditAnywhere, meta = (EditCondition = "QuestType == EQuestType::CompletedQuest || QuestType == EQuestType::RequiredQuest", EditConditionHides))
	FGameplayTag CompletedQuestTag;
	
	UPROPERTY(EditAnywhere, meta = (EditCondition = "bLoadQuestMesh", EditConditionHides))
	FGameplayTag LoadQuestTag;
	
	FOnLoadQuest OnLoadQuest;
	
	// Called when the game starts
	virtual void BeginPlay() override;
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,FActorComponentTickFunction* ThisTickFunction) override;
	
	void CompletedQuest() const;
	bool RequiredQuest() const;
	
};
