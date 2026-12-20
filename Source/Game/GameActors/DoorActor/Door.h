// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerInterfaces/InteractiveInterfaces/Interact.h"
#include "Door.generated.h"

class UTimelineComponent;
UCLASS()
class GAME_API ADoor : public AActor, public IInteract
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	
	UPROPERTY(EditAnywhere, Category= "Fill")
	UCurveFloat* DoorOpenCurve;
	UPROPERTY(EditAnywhere, Category= "Fill")
	UStaticMeshComponent* DoorFrame;
	UPROPERTY(EditAnywhere, Category= "Fill")
	UStaticMeshComponent* Door;
	
	
	UPROPERTY(EditAnywhere)
	UTimelineComponent* DoorTimeline;
	
	UPROPERTY(EditAnywhere, Category= "Fill")
	float DoorRotation = 90.0f;
	UPROPERTY(EditAnywhere, Category= "Fill")
	bool bDoorLocked;
	UPROPERTY(EditAnywhere, Category= "Fill")
	bool bDoorOpened;
	
	/*Door Functions*/
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void OpenDoor(float Value);
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent)
	void CloseDoor();
	
	
	
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;
	
	
	
};
