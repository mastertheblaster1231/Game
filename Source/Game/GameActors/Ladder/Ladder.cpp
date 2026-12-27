// Fill out your copyright notice in the Description page of Project Settings.


#include "Ladder.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Player/Player Character/GameCharacter.h"
#include "Player/ActorComponents/ClimbingComponent/ClimbComponent.h"




// Sets default values
ALadder::ALadder()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	LadderMesh   = CreateDefaultSubobject<UStaticMeshComponent>("LadderMesh");
	
	UpClimbBox   = CreateDefaultSubobject<UBoxComponent>("ClimbBox");
	DownClimbBox = CreateDefaultSubobject<UBoxComponent>("DownClimbBox");
	
	UpCapsule    =  CreateDefaultSubobject<UCapsuleComponent>("UpCapsule");
	DownCapsule  =  CreateDefaultSubobject<UCapsuleComponent>("DownCapsule");
	FinalDestinationCapsule =  CreateDefaultSubobject<UCapsuleComponent>("FinalDestinationCapsule");
	
	
	LadderMesh->SetupAttachment  (RootComponent);
	UpClimbBox->SetupAttachment  (LadderMesh);
	DownClimbBox->SetupAttachment(LadderMesh);
	DownCapsule->SetupAttachment (LadderMesh);
	UpCapsule->SetupAttachment  (LadderMesh);
	FinalDestinationCapsule->SetupAttachment(LadderMesh);
	

}

// Called when the game starts or when spawned
void ALadder::BeginPlay()
{
	Super::BeginPlay();
	
	UpClimbBox->OnComponentBeginOverlap.AddDynamic(this, &ALadder::OnUpOverlapBegin);
	DownClimbBox->OnComponentBeginOverlap.AddDynamic(this, &ALadder::OnDownOverlapBegin);
	
	UpClimbBox->OnComponentEndOverlap.AddDynamic(this, &ALadder::OnUpOverlapEnd);
	DownClimbBox->OnComponentEndOverlap.AddDynamic(this, &ALadder::OnDownOverlapEnd);
	
}

// Called every frame
void ALadder::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALadder::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);
	
	if (!bCanClimb) return;
	TObjectPtr<AGameCharacter> Player =  Cast<AGameCharacter>(PlayerCharacter);
	if (!Player) return;
	TObjectPtr<UClimbComponent> ClimbComp = Player->FindComponentByClass<UClimbComponent>();
	if (!ClimbComp) return;
	
	ClimbComp->LadderActor = this;
	ClimbComp->StartClimbing();
	ClimbComp->AlignCharacter(AlignLocation);
}


/*Allows Climb from Up to Down*/
void ALadder::OnUpOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                               UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TObjectPtr<AGameCharacter> PlayerCharacter = Cast<AGameCharacter>(OtherActor);
	if (!PlayerCharacter) return;
	bCanClimb = true;
	AlignLocation  =	UpCapsule->GetComponentLocation();
}

void ALadder::OnDownOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TObjectPtr<AGameCharacter> PlayerCharacter = Cast<AGameCharacter>(OtherActor);
	if (!PlayerCharacter) return;
	bCanClimb = true;
	AlignLocation  =	DownCapsule->GetComponentLocation();
}


void ALadder::OnDownOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                               UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	
	TObjectPtr<AGameCharacter> PlayerCharacter = Cast<AGameCharacter>(OtherActor);
	if (!PlayerCharacter) return;

}

void ALadder::OnUpOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	TObjectPtr<AGameCharacter> PlayerCharacter = Cast<AGameCharacter>(OtherActor);
	if (!PlayerCharacter) return;
}

