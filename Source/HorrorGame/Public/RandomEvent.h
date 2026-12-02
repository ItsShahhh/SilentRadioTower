#pragma once
#include "CoreMinimal.h"
#include "RandomEvent.generated.h"

UENUM(BlueprintType)
enum class ERandomEvent : uint8
{
	Satellite UMETA(DisplayName = "Satellite"),
	Generator UMETA(DisplayName = "Generator"),
};