// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PlayerInterfaces/InteractiveInterfaces/Interact.h"
#include "Ladder.generated.h"

class UCapsuleComponent;
class UBoxComponent;
UCLASS()
class GAME_API ALadder : public AActor, public IInteract
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ALadder();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	virtual void Interact_Implementation(AGameCharacter* PlayerCharacter) override;
	
	
#pragma region ClimbVariables
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMeshComponent> LadderMesh;
	
	UPROPERTY(EditAnywhere, Category = "Climb")
	TObjectPtr<UBoxComponent> DownClimbBox;
	
	UPROPERTY(EditAnywhere, Category = "Climb")
	TObjectPtr<UBoxComponent> UpClimbBox;
	
	UPROPERTY(EditAnywhere, Category = "Climb")
	TObjectPtr<UCapsuleComponent> UpCapsule;
	
	UPROPERTY(EditAnywhere, Category = "Climb")
	TObjectPtr<UCapsuleComponent> DownCapsule;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UCapsuleComponent> FinalDestinationCapsule;
	
	UPROPERTY()
	FVector AlignLocation;
	
	
	UPROPERTY(VisibleAnywhere, Category = "Climb")
	bool bCanClimb; /*Checks can we Climb or not*/
	UPROPERTY(VisibleAnywhere, Category = "Climb")
	bool bisClimbing; /*Checks is Character still Climbing*/
	
	
#pragma endregion ClimbVariables

	
#pragma region ClimbInteractFunction

	/*Allows Climb from Up to Down*/
	UFUNCTION()
	void OnUpOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
	);
	
	UFUNCTION()
	void OnDownOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
	);
	
	/*Stops Interacting from Down ward*/
	UFUNCTION()
	void OnDownOverlapEnd(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
	);
	
	/*stops interacting type*/
	UFUNCTION()
	void OnUpOverlapEnd(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex
	);
	
	
#pragma endregion ClimbInteract
};
