// Fill out your copyright notice in the Description page of Project Settings.


#include "Switch.h"
#include "GameActors/Electricity Components/Generator/Generator.h"
#include "GameActors/Electricity Components/Light Instances/LightDevices.h"


// Sets default values
ASwitch::ASwitch()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SwitchFrame =CreateDefaultSubobject<UStaticMeshComponent>("SwitchFrame");
	Switch = CreateDefaultSubobject<UStaticMeshComponent>("Switch");
	Switch->SetupAttachment(SwitchFrame);
	SwitchFrame->SetupAttachment(SceneRoot);
	
}

/*Sends Data to Generator Actor through Interface*/
void ASwitch::SendSwitchData()
{
	
	if (PowerGenerator.GetClass()->ImplementsInterface(UElectricityInterface::StaticClass()))
	{
		Execute_SendOnSwitches( PowerGenerator, this , TotalPowerConsumption);
		GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Yellow , TEXT("Sending  Data to Generator"));
	}
	
}

void ASwitch::OnLights()
{
	if (this->ConnectedLightDevices.IsEmpty()) return;
	
	GEngine->AddOnScreenDebugMessage(42, 2.0f, FColor::Green, "AAAAAHHHH");
		for (auto Light : this->ConnectedLightDevices)
		{
			if (!Light.Key) continue;
			Light.Key->OnLight(); /*On Lights*/
			
			TotalPowerConsumption  = 0.0f ; 
			TotalPowerConsumption +=  Light.Value; 	/*Adding  total Lights PowerConsumption */
		}
}

void ASwitch::OffLights()
{
	if (ConnectedLightDevices.IsEmpty()) return;
	
	for (auto Light : this->ConnectedLightDevices)
	{
		if (!Light.Key) continue;
		GEngine->AddOnScreenDebugMessage(42, 2.0f, FColor::Green, "AAAAAHHHH22222");
		Light.Key->OffLight();  /*Off Lights*/
	}
	TotalPowerConsumption  *= -1.0f;  /*making 0  PowerConsumption and reversing to subtract */
}

void ASwitch::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);
	if ( IsSwitchOn() )
	{
		
		//if (!PowerGenerator) return;
	
		if (!PowerGenerator->SwitchesOn.Find(this)) return;
		PowerGenerator->SwitchesOn.Remove(this) ;
		  /*turn   off light*/
		
		PowerGenerator->SwitchesOn.FindOrAdd(this) = TotalPowerConsumption;

		
		OffLights();
	}else
	{
		//if (!PowerGenerator) return;
		if (!PowerGenerator->IsGeneratorOn()) return;
		/*turn on lights*/
		OnLights(); 
		PowerGenerator->SwitchesOn.FindOrAdd(this) = TotalPowerConsumption;
		/*GEngine->AddOnScreenDebugMessage(
		-1, // Use a fixed int like 10 to overwrite instead of stacking
		2.0f,
		FColor::Yellow,
		FString::Printf(TEXT("TotalPowerConsumption: %.1f"), TotalPowerConsumption));*/
	}
	
	bIsSwitchOn = !bIsSwitchOn;
	SendSwitchData();  /* Sends Data to Generator after offing  the electricity */
}

// Called when the game starts or when spawned
void ASwitch::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ASwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

