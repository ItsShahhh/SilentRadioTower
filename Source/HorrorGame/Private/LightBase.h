// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightBase.generated.h"

enum class ERandomEvent : uint8;
class USpotLightComponent;
class URectLightComponent;
class ULightComponent;
class UWorldSystem;

UENUM()
enum class ELightType : uint8 
{
	RectLight UMETA(DisplayName = "RectLight"),
	SpotLight UMETA(DisplayName = "SpotLight"),
};

UCLASS()
class ALightBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALightBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> SceneComp;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpotLightComponent> SpotLightComp;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<URectLightComponent> RectLightComp;
	
	UPROPERTY(EditDefaultsOnly)
	ELightType LightType;

private:
	UFUNCTION()
	void ToggleLight(const bool ToggleLight) const;
	
	UFUNCTION()
	void RandEventPower(const ERandomEvent SelRandEvent) const;
	
	UPROPERTY()
	TObjectPtr<ULightComponent> MainLightComp;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;


};
