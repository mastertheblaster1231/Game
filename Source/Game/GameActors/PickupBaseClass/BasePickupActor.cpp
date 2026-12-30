// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePickupActor.h"
#include "Player/Player Character/GameCharacter.h"


// Sets default values
ABasePickupActor::ABasePickupActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	ActorMesh = CreateDefaultSubobject<UStaticMeshComponent>(FName("ActorMesh"));	
	this->ActorMesh->SetSimulatePhysics(true);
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
	(ActorData.bisObjectPicked) ? DropPickup_Implementation(PlayerCharacter) : PickUp_Implementation(PlayerCharacter);
	ActorData.bisObjectPicked = !ActorData.bisObjectPicked;
}

void ABasePickupActor::UseItem_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::UseItem_Implementation(PlayerCharacter);
	
}

/*Set Object Position after Picking Up*/
void ABasePickupActor::SetObjectPosition_Implementation()
{
	this->ActorMesh->SetRelativeTransform(ActorTransform);
}


void ABasePickupActor::PickUp_Implementation(AGameCharacter* PlayerCharacter)
{
	AGameCharacter* Player = Cast<AGameCharacter>(PlayerCharacter);
	if (!Player) return;
	
	this->SetActorEnableCollision(false);
	FAttachmentTransformRules AttachmentRule = FAttachmentTransformRules::SnapToTargetIncludingScale;
	this->ActorMesh->SetSimulatePhysics(false); /*Off Simulation of Physics*/
	this->AttachToActor(Player, AttachmentRule);
	SetObjectPosition(); /*Object Position*/
	Player->PickedupActor = this;
	GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Black, TEXT("Attached Actor"));
}

void ABasePickupActor::DropPickup_Implementation(AGameCharacter* PlayerCharacter)
{
	AGameCharacter* Player = Cast<AGameCharacter>(PlayerCharacter);
	if (!Player) return;
	
	FDetachmentTransformRules DetachRule = FDetachmentTransformRules::KeepWorldTransform;
	this->DetachFromActor(DetachRule);
	this->SetActorEnableCollision(true);
	Player->PickedupActor = nullptr; /*Removing PickedObject and Making Null Object*/
	this->ActorMesh->SetSimulatePhysics(true);
	ActorData.bisObjectPicked = !ActorData.bisObjectPicked;
}


/*Basic Transformation of Actor
 *
 * (Rotation=(X=0.089563,Y=0.056964,Z=-0.048688,W=0.993158),
 * Translation=(X=107.000000,Y=50.000000,Z=6.000000),
 * Scale3D=(X=0.420000,Y=0.420000,Z=0.420000))
 * 
 */