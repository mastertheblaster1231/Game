// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UObject/Object.h"
#include "lineTraceComponent.generated.h"

/**
 * 
 */
UCLASS()
class GAME_API UlineTraceComponent : public UActorComponent
{
	GENERATED_BODY()
	
public: 
	UFUNCTION(BlueprintCallable)                                          
	bool SphereTraceComponent ( const UObject* WorldContextObject,
		const FVector Start,
		const FVector End,
		FHitResult& OutHit
	);  
	
	
};

