// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SimpleTimeline.generated.h"


class UTimelineComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAME_API USimpleTimeline : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	USimpleTimeline();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTimelineComponent> Timeline;
	
	UPROPERTY(EditAnywhere)
	UCurveFloat* TimelineCurve;
	
	UFUNCTION()
	void UpdateTimeline(float Value);
	
	UFUNCTION()
	void StartTimeline(FVector InSource,  FVector InTarget);
	
	UFUNCTION()
	void ReverseTimeline();
	
	UPROPERTY(EditAnywhere)
	FVector Source;
	UPROPERTY(EditAnywhere)
	FVector Target;
	
};
