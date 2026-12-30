// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameActors/PickupBaseClass/BasePickupActor.h"
#include "Fuel.generated.h"

UCLASS()
class GAME_API AFuel : public ABasePickupActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AFuel();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void UseItem_Implementation(AGameCharacter* PlayerCharacter) override;
	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere,  Category = "Fill")
	float TotalFixedFuelQuantity = 20.0f;
	
	UPROPERTY(EditAnywhere,  Category = "Fill")
	float FuelQuantity = 20.0f;
};
