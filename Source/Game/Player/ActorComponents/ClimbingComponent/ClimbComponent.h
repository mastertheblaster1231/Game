// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameActors/Ladder/Ladder.h"
#include "ClimbComponent.generated.h"


class USimpleTimeline;
class ALadder;
class UTimelineComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAME_API UClimbComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UClimbComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "info")
	TObjectPtr<ALadder> LadderActor;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	UCurveFloat* AlignCurve;
	
	UPROPERTY()
	UTimelineComponent* LadderTimeline;
	FVector PlayerLocation ;
	FVector AlignLocation ;
	
	UPROPERTY()
	TObjectPtr<USimpleTimeline> Timeline;
	
	bool  isClimbing();
	
	UFUNCTION()
	void StartClimbing();
	
	UFUNCTION()
	void Climbvertically(float ClimbSpeed);
	
	UFUNCTION()
	void StopClimbing();
	
	UFUNCTION()
	void AlignCharacter(FVector TargetLocation);
	
	UFUNCTION()
	void SmoothAlign(float Value);
	
	UFUNCTION()
	bool CheckClimbHeight(float ZLength);
	
	UFUNCTION()
	void MoveFinalDestination(FVector CharLcoation);
	
	
};
