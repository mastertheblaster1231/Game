#pragma once
#include "CoreMinimal.h"
#include "ActionStates.generated.h"

UENUM(BlueprintType)
enum class EActionStates : uint8{
	
	Walk            UMETA(DisplayName = "Walk"),
	Sprint          UMETA(DisplayName = "Run"),
	Crouch         UMETA(DisplayName = "Crouch"),
	Climb           UMETA(DisplayName = "Climb"),
};