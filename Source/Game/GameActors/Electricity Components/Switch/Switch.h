// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameInterfaces/ElectricityInterface/ElectricityInterface.h"
#include "GameInterfaces/InteractiveInterfaces/Interact.h"
#include "Switch.generated.h"

class AGenerator;
class ALightDevices;

UCLASS()
class GAME_API ASwitch : public AActor , public IInteract, public IElectricityInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASwitch();
	
	UPROPERTY(EditAnywhere)
	float TotalPowerConsumption = 0.0f ; 
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USceneComponent> SceneRoot;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> SwitchFrame;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> Switch;
	UPROPERTY(EditAnywhere ,  Category = "Fill")
	TMap<TObjectPtr<ALightDevices>, float> ConnectedLightDevices;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<AGenerator> PowerGenerator;
	
	UFUNCTION()
	void SendSwitchData();
	
	
	UPROPERTY(EditAnywhere,  Category = "Fill")
	bool bIsSwitchOn;
	
	UFUNCTION()
	bool IsSwitchOn(){ return bIsSwitchOn;} ;
	
	UFUNCTION()
	void OnLights();
	UFUNCTION()
	void OffLights();
	
	
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
