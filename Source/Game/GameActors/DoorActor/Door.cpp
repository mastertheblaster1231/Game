// Fill out your copyright notice in the Description page of Project Settings.


#include "Door.h"
#include "Components/TimelineComponent.h"

// Sets default values
ADoor::ADoor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	DoorFrame =  CreateDefaultSubobject<UStaticMeshComponent>( TEXT("DoorFrame"));
	Door      =  CreateDefaultSubobject<UStaticMeshComponent>( TEXT("Door"));
	Door->SetupAttachment(DoorFrame);
	
	DoorTimeline =  CreateDefaultSubobject<UTimelineComponent>( TEXT("DoorTimeline"));
	
}

// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	
	if (!DoorOpenCurve) return;
	
	FOnTimelineFloat DoorHandleTimelineFloat;
	DoorHandleTimelineFloat.BindDynamic(this, &ADoor::OpenDoor);
	DoorTimeline->AddInterpFloat(DoorOpenCurve, DoorHandleTimelineFloat);
	
}

// Called every frame
void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ADoor::OpenDoor_Implementation(float Value)
{
	FRotator Rot = FRotator(0, Value*DoorRotation, 0);
	Door->SetRelativeRotation(Rot);
}

void ADoor::CloseDoor_Implementation()
{
}

void ADoor::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);
	
	if (bDoorLocked) return; 
	 
	(!bDoorOpened) ? DoorTimeline->Play() : DoorTimeline->Reverse();  
	bDoorOpened = !bDoorOpened;
	
}

