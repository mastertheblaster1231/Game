// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CrouchComponent.generated.h"

class UTimelineComponent;
class ACharacter;
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAME_API UCrouchComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCrouchComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UTimelineComponent> CameraTimeline;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<UCurveFloat> CameraSpeedCurve;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	float CamZCrouchLocation = 100.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
       float CamZlocation= 0.0f ;
	
	UFUNCTION()
	void CrouchCamera();
	
	UFUNCTION()
	void CamMoveDown(float Value);
	
	UFUNCTION()
	void StartCrouch();
	UFUNCTION()
	void StopCrouch();
	
	UFUNCTION()
	void ToggleCrouch();
	
	UFUNCTION()
	bool IsCrouching();
	
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CrouchSpeed =  150.0 ;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CrouchHalfHeight = 44.0f;
	
private:
	UPROPERTY()
	TObjectPtr<ACharacter> Character;
};
