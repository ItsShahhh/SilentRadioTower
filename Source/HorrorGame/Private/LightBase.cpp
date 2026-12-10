// Fill out your copyright notice in the Description page of Project Settings.


#include "LightBase.h"
#include "RandomEvent.h"
#include "WorldSystem.h"
#include "Components/SpotLightComponent.h"
#include "Components/RectLightComponent.h"

// Sets default values
ALightBase::ALightBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	SceneComp = CreateDefaultSubobject<USceneComponent>("SceneComponent");
	SetRootComponent(SceneComp);
}

// Called when the game starts or when spawned
void ALightBase::BeginPlay()
{
	Super::BeginPlay();
	
	UWorldSystem* WorldSystem = GetWorld()->GetSubsystem<UWorldSystem>();
	checkf(WorldSystem, TEXT("Failed To Get World System In Light Base"))
	
	WorldSystem->OnUpdateLight.AddDynamic(this, &ALightBase::ToggleLight);
	WorldSystem->OnUpdateRandomEvent.AddDynamic(this, &ALightBase::RandEventPower);
}

void ALightBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	switch (LightType)
	{
	case ELightType::RectLight:
		if (SpotLightComp)
		{
			SpotLightComp->DestroyComponent();
			SpotLightComp = nullptr;
		}
		
		if (!RectLightComp)
		{
			RectLightComp = NewObject<URectLightComponent>(this, TEXT("RectLightComponent"));
			RectLightComp->SetupAttachment(SceneComp);
			RectLightComp->RegisterComponent();
		}
		
		MainLightComp = RectLightComp;
		break;
		
	case ELightType::SpotLight:
		
		if (RectLightComp)
		{
			RectLightComp->DestroyComponent();
			RectLightComp = nullptr;
		}
		
		if (!SpotLightComp)
		{
			SpotLightComp = NewObject<USpotLightComponent>(this, TEXT("SpotLightComponent"));
			SpotLightComp->SetupAttachment(SceneComp);
			SpotLightComp->RegisterComponent();
		}
		
		MainLightComp = SpotLightComp;
		break;
		
	default:
		break;
	}
}

// Called every frame
void ALightBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALightBase::ToggleLight(const bool ToggleLight) const
{
	MainLightComp->SetVisibility(ToggleLight);
}

void ALightBase::RandEventPower(const ERandomEvent SelRandEvent) const
{
	if (SelRandEvent == ERandomEvent::Generator)
	{
		MainLightComp->SetVisibility(false);
	}
}

