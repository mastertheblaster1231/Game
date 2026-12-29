// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ElectricityInterface.generated.h"

class ASwitch;
// This class does not need to be modified.
UINTERFACE()
class UElectricityInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class GAME_API IElectricityInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION( BlueprintNativeEvent, BlueprintCallable, Category = "Power" )
	void  SendOnSwitches(ASwitch* Switch , float TotalPowerConsumption);
};
