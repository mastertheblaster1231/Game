// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Cust_DataTypes/Struct/ActorStruct.h"
#include "GameInterfaces/InteractiveInterfaces/Interact.h"
#include "BasePickupActor.generated.h"

UCLASS()
class GAME_API ABasePickupActor : public AActor, public IInteract
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABasePickupActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;
	virtual void UseItem_Implementation(AGameCharacter* PlayerCharacter) override;
	
#pragma region ActorCreation
	
	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* ActorMesh;
	
	UPROPERTY(EditAnywhere, Category = "Details")
	FActorData ActorData;
	
	UPROPERTY(EditAnywhere, Category = "Details")
	FTransform ActorTransform;
	
#pragma endregion ActorCreation
	
#pragma	region ActorFunctions
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void PickUp(AGameCharacter* PlayerCharacter);
	
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void DropPickup(AGameCharacter* PlayerCharacter);
	
	UFUNCTION(BlueprintCallable,BlueprintNativeEvent)
	void SetObjectPosition();
	#pragma endregion ActorFunctions
};
