// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerInterfaces/InteractiveInterfaces/Interact.h"
#include "Push.generated.h"

class UBoxComponent;

UCLASS()
class GAME_API APush : public AActor, public IInteract
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	APush();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
#pragma  region PushObjectData
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMeshComponent* StaticMesh;  /*Box  mesh*/
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UBoxComponent* BoxComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bisPusable = false; /*Checks Close Enough to start interacting ? */
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bisPushing = false; /*Checks is Player Still pushing This Actor*/
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bisHolding =  false; /*Checks is Player Still Holding Interactive key "E"*/
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D CharacterMovementVector;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BoxPushStrength = 100.0f;
	
#pragma endregion PushObjectData
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;
	
#pragma region PushFunctions
	
	/*Begin Overlap Functoion*/
	UFUNCTION()
	void OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
);
	
	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex);
	
	UFUNCTION()
	void PushBox(FVector2D Vector);
	
	UFUNCTION()
	void StopPush(AGameCharacter* PlayerCharacter);
	
#pragma endregion PushFunctions
};
