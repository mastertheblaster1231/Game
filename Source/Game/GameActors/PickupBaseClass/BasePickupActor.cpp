// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePickupActor.h"
#include "Player/Player Character/GameCharacter.h"


// Sets default values
ABasePickupActor::ABasePickupActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ActorMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("ActorMesh"));	
}

// Called when the game starts or when spawned
void ABasePickupActor::BeginPlay()
{
	Super::BeginPlay();
	
	
	
}

// Called every frame
void ABasePickupActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABasePickupActor::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);

	/*Pick Up and Drop
	   E - PickUp 
	   X - Drop 
	   */
	(ActorData.bisObjectPicked) ? PickUp_Implementation(PlayerCharacter) : DropPickup_Implementation(PlayerCharacter);
	ActorData.bisObjectPicked = !ActorData.bisObjectPicked;
}


void ABasePickupActor::PickUp_Implementation(AGameCharacter* PlayerCharacter)
{
	AGameCharacter* Player = Cast<AGameCharacter>(PlayerCharacter);
	if (!Player) return;
	
	this->SetActorEnableCollision(false);
	FAttachmentTransformRules AttachmentRule = FAttachmentTransformRules::SnapToTargetIncludingScale;
	this->AttachToActor(Player, AttachmentRule);
	Player->PickedupActor = this;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Black, TEXT("Attached Actor"));
	
}

void ABasePickupActor::DropPickup_Implementation(AGameCharacter* PlayerCharacter)
{
	AGameCharacter* Player = Cast<AGameCharacter>(PlayerCharacter);
	if (!Player) return;
	
	FDetachmentTransformRules DetachRule = FDetachmentTransformRules::KeepWorldTransform;
	this->DetachFromActor(DetachRule);
	
}

