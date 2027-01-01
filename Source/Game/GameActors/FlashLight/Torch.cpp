// Fill out your copyright notice in the Description page of Project Settings.


#include "Torch.h"

#include "Camera/CameraComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Player/Player Character/GameCharacter.h"


// Sets default values
ATorch::ATorch()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	Pointlight = CreateDefaultSubobject<UPointLightComponent>("Pointlight");
	Spotlight = CreateDefaultSubobject<USpotLightComponent>("Spotlight");
	
	Spotlight->SetupAttachment(Pointlight);
	Pointlight->SetupAttachment(ActorMesh);
	
	
	Pointlight->SetLightColor(TorchPointlightColor);
	Spotlight->SetLightColor(TorchSpotLightColor);
	Pointlight->SetIntensity(9000.0f);
	Spotlight->SetIntensity(8000.0f);
	
}

// Called when the game starts or when spawned
void ATorch::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATorch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATorch::UseItem_Implementation(AGameCharacter* PlayerCharacter)
{
	Super::UseItem_Implementation(PlayerCharacter);
	
	if (bOnTorch)
	{
		OffTorch();
		
	}else
	{
		//if (AvailableCharge <= 0.0f) return;
		OnTorch();
		
	}
	bOnTorch = !bOnTorch;
	
	
}

void ATorch::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	Super::Interact_Implementation(PlayerCharacter);
	
	AGameCharacter* Player  = Cast<AGameCharacter>(PlayerCharacter);
	if (!Player) return;
	AttachToComponent(Player->GetFirstPersonCameraComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
	this->SetActorRelativeTransform(ActorTransform);
	StartTimer();
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Blue , TEXT("Torch Picked up "));
}

void ATorch::OnTorch()
{
	
	if (AvailableCharge <= 0.0f)  return;
	StartTimer();
	Pointlight->SetVisibility(true);
	Spotlight->SetVisibility(true);
	
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Blue , TEXT("Torch On"));
	
}

void ATorch::OffTorch()
{
	
	Pointlight->SetVisibility(false);
	Spotlight->SetVisibility(false);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Blue , TEXT("Torch Off"));
	StopTimer();
	
	
}

void ATorch::ChargeTorch()
{
	
}

void ATorch::StartTimer()
{
	BurnTorchEnery();
}

void ATorch::StopTimer()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().ClearTimer(TorchTickHandle);
}

void ATorch::BurnTorchEnery()
{
	UWorld* World = GetWorld();
	if (!World) return;
	 
	World->GetTimerManager().SetTimer(
	TorchTickHandle, [this]()
		{
		if (AvailableCharge <= 0.0f) 
		{ 
			OffTorch();		
			return;
		}
			AvailableCharge =   FMath::Max(0, AvailableCharge -= ReduceCharge);
		},
		TorchDrainInterval,
		true
		);
	
	
}

