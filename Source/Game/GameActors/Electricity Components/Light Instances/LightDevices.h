// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightDevices.generated.h"

class USpotLightComponent;

UCLASS()
class GAME_API ALightDevices : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALightDevices();
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> SpotLightMesh;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USceneComponent> SceneRoot;
	UPROPERTY(EditAnywhere)
	TObjectPtr<USpotLightComponent> SpotLight;

	UPROPERTY(EditAnywhere ,  Category = " Fill ")
	float  PowerConsumption  = 0.0f;
 	
	UPROPERTY(EditAnywhere , Category = "Fill")
	FColor LightColor;
	
	UFUNCTION(BlueprintCallable)
	void OnLight();
	
	UFUNCTION(BlueprintCallable)
	void OffLight();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
