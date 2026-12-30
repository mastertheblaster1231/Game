// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameInterfaces/ElectricityInterface/ElectricityInterface.h"
#include "GameInterfaces/InteractiveInterfaces/Interact.h"
#include "Generator.generated.h"

class ASwitch;
class UPointLightComponent;
class UBoxComponent;

UCLASS()
class GAME_API AGenerator : public AActor, public  IInteract, public IElectricityInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGenerator();
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> GeneratorMesh;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> GeneratorHandle;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UBoxComponent>GeneratorOverlapBox;
	UPROPERTY(EditAnywhere)
	 TObjectPtr<UPointLightComponent>LightIndicator;
	UPROPERTY(VisibleAnywhere ,  Category = " Fill ")
	TMap<TObjectPtr<ASwitch> , float  > SwitchesOn;
	UPROPERTY(VisibleAnywhere, category = " Fill ") /* Total Generator Power*/
	float TotalGeneratorPower = 100.0f; 
	UPROPERTY(EditAnywhere, category = " Fill ") /* Avaliable generator Power After  power consumption*/
	float AvaliableGeneratorPower = 100.0f;
	
	
	UPROPERTY(EditAnywhere)
	bool bisGeneratorOn;
	
	UFUNCTION(BlueprintCallable)
	bool IsGeneratorOn() {return bisGeneratorOn;};
	UPROPERTY(EditAnywhere)
	bool bCanInteractGenerator;
	
#pragma region Timer
	
	FTimerHandle TimerHandle;
	
	UPROPERTY(EditAnywhere, category = " Fill ")
	float  DrainInterval = 5.0f;
	UPROPERTY(VisibleAnywhere	, category = " Fill ")
	float IncomingPowerConsumption = 0.0f;
	
	/*Get Timer (PowerConsumer)  Controls*/
	void StartDrain();
	void StopDrain();
	void PauseDrain(); 
	void ResumeDrain();
	void UpdateIncomingPowerConsumption();
	void SimpleGeneratorOn(); /*simple On generator when generator offs */
#pragma endregion

	UFUNCTION()
	bool bIsGeneratorOn() {return bisGeneratorOn;};
	UFUNCTION(Blueprintable, BlueprintCallable)
	void OnGenerator();
	UFUNCTION(Blueprintable, BlueprintCallable)
	void OffGenerator();
	UFUNCTION()
	void RefuelGenerator( float Quantity);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	/*Overlap Start Function*/
	UFUNCTION()
	void OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
	);
	
	/*Overlap end Function*/
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
	);
	
	virtual void SendOnSwitches_Implementation(ASwitch* Switch , float TotalPowerConsumption) override;
	
	UFUNCTION()
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
