// Fill out your copyright notice in the Description page of Project Settings.


#include "LightDevices.h"
#include "Components/SpotLightComponent.h"

// Sets default values
ALightDevices::ALightDevices()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SpotLightMesh = CreateDefaultSubobject<UStaticMeshComponent>("SpotLightMesh");
	SpotLight = CreateDefaultSubobject<USpotLightComponent>("SpotLight");
	SpotLight->SetupAttachment(SpotLightMesh);
	SpotLight->SetLightColor(LightColor);
	SpotLightMesh->SetupAttachment(SceneRoot);
	
}

void ALightDevices::OnLight()
{
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT(" Light ON"));
	SpotLight->SetVisibility(true);
}

void ALightDevices::OffLight()
{
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT(" Light Off"));
	SpotLight->SetVisibility(false);
}

void ALightDevices::BeginPlay()
{
	Super::BeginPlay();
	SpotLight->SetLightColor(LightColor);
}

void ALightDevices::Tick(float DeltaTime)
{
	
	Super::Tick(DeltaTime);
	
}

// Called when the game starts or when spawned


