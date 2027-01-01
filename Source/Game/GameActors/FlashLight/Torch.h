// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameActors/PickupBaseClass/BasePickupActor.h"
#include "Torch.generated.h"

class UPointLightComponent;
class USpotLightComponent;

UCLASS()
class GAME_API ATorch : public ABasePickupActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATorch();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void UseItem_Implementation(AGameCharacter* PlayerCharacter) override;
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<USceneComponent> Root;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	TObjectPtr<USpotLightComponent> Spotlight;	
	
	UPROPERTY(EditAnywhere, Category = "fill")
	TObjectPtr<UPointLightComponent> Pointlight;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	FColor TorchSpotLightColor;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	FColor TorchPointlightColor;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	float TotalAvailableCharge = 100.0f;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	float AvailableCharge  = 80.0f;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	float TorchDrainInterval = 2.0f;
	
	UPROPERTY(EditAnywhere, Category = "fill")
	float ReduceCharge = 4.0f;
	
	UPROPERTY(VisibleAnywhere, Category = "fill")
	bool bOnTorch = false;
	
	FTimerHandle TorchTickHandle;
	
	UFUNCTION()
	void BurnTorchEnery();
	
	UFUNCTION()
	void OnTorch();
	
	UFUNCTION()
	void OffTorch();
	
	UFUNCTION()
	void  ChargeTorch();
	
	UFUNCTION()
	void StartTimer();
	
	UFUNCTION()
	void StopTimer();
	
	
};


/* Torch position
 *{
	"Tagged": [
		[
			"RelativeLocation",
			"(X=39.000000,Y=25.000000,Z=-18.000000)"
		],
		[
			"RelativeRotation",
			"(Pitch=1.000000,Yaw=-12.000000,Roll=148.000000)"
		],
		[
			"RelativeScale3D",
			"(X=0.342500,Y=0.342500,Z=0.342500)"
		]
	]
}
 * 
 * 
 * 
 */