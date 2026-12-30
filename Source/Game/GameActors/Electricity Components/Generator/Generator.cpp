// Fill out your copyright notice in the Description page of Project Settings.


#include "Generator.h"

#include "Components/BoxComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameActors/Electricity Components/Switch/Switch.h"
#include "GameFramework/Character.h"
// Sets default values
AGenerator::AGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	GeneratorMesh           = CreateDefaultSubobject<UStaticMeshComponent>("GeneratorMesh");
	GeneratorHandle        = CreateDefaultSubobject<UStaticMeshComponent>("GeneratorHandle");
	GeneratorOverlapBox= CreateDefaultSubobject<UBoxComponent>("GeneratorOverlap");
	LightIndicator            = CreateDefaultSubobject<UPointLightComponent>("LightIndicator");
	
	GeneratorHandle            ->SetupAttachment(GeneratorMesh);
	GeneratorOverlapBox    ->SetupAttachment(GeneratorMesh);
	LightIndicator                ->SetupAttachment(GeneratorMesh);
}

/*On generator Code*/
void AGenerator::OnGenerator()
{
	if (!bCanInteractGenerator) return;
	for (auto Switch : SwitchesOn)
	{
		if (!Switch.Key) return;
		Switch.Key->OnLights();
	}
	UpdateIncomingPowerConsumption();
	LightIndicator->SetLightColor(FColor::Green); 
	
	StartDrain();  /*Start Consuming Power*/
}

/*Off generator Code*/
void AGenerator::OffGenerator()
{
	LightIndicator->SetLightColor(FColor::Red);
	 
	for (auto Switch : SwitchesOn)
	{
		if (!Switch.Key) return;
		Switch.Key->OffLights();
	}
	
	PauseDrain(); /*Pause Consuming Power*/
}

/*Refueling the Generator*/
void AGenerator::RefuelGenerator(  float Quantity )
{
	if (!bCanInteractGenerator) return;
	if (IsGeneratorOn())
	{
		if (AvaliableGeneratorPower >= 0.0f)
		{
			SimpleGeneratorOn();
		}
	}
	
}

void AGenerator::StartDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	/*Subtracts  it from AvaliableGenerator power every IncomingPowerConsumption seconds*/
	World->GetTimerManager().SetTimer(TimerHandle , [this]()
	{
		if (AvaliableGeneratorPower <= 0.0f) { OffGenerator();  return;}
		/*Helps to stop at exactly 0,0f ,  and don't allow values like -1,-2*/
		GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerStarted"));
		AvaliableGeneratorPower = FMath::Max(0.0f , AvaliableGeneratorPower - IncomingPowerConsumption);
	} , 
	DrainInterval , true);

}

// Stop cancels and clears the timer;
void AGenerator::StopDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().ClearTimer(TimerHandle);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerStopped"));
}

// Pause (freezes the 5s countdown where it is)
void AGenerator::PauseDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().PauseTimer(TimerHandle);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerPaused"));
}

// Unpause (resumes from the remaining time)
void AGenerator::ResumeDrain()
{
	UWorld* World = GetWorld();
	if (!World) return;
	World->GetTimerManager().UnPauseTimer(TimerHandle);
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("TimerUnpaused"));
}

void AGenerator::UpdateIncomingPowerConsumption()
{
	
	for (auto Switch : SwitchesOn)
	{
		if (!Switch.Key) return;
		IncomingPowerConsumption += Switch.Value;
		
		GEngine->AddOnScreenDebugMessage(-1, 
2.0f,
FColor::Yellow,
FString::Printf(TEXT("Consumption: %.1f , value :   %.1f"), Switch.Value , IncomingPowerConsumption)
);	
	}
	
	
}

void AGenerator::SimpleGeneratorOn()
{
	
	if (!bCanInteractGenerator) return;
	for (auto Switch : SwitchesOn)
	{
		if (!Switch.Key) return;
		Switch.Key->OnLights();
	}
	LightIndicator->SetLightColor(FColor::Green); 
	
	StartDrain();  /*Start Consuming Power*/
}

// Called when the game starts or when spawned
void AGenerator::BeginPlay()
{
	Super::BeginPlay();
	IncomingPowerConsumption = 0.5f;    /*Consume power when generator is only on no other switches are oned*/
	GeneratorOverlapBox->OnComponentBeginOverlap.AddDynamic(this ,  &AGenerator::OnOverlapBegin);
	GeneratorOverlapBox->OnComponentEndOverlap.AddDynamic(this ,  &AGenerator::OnOverlapEnd);
}

void AGenerator::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character) return;
	bCanInteractGenerator = true;
}

void AGenerator::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character) return;
	bCanInteractGenerator = false;
}

void AGenerator::SendOnSwitches_Implementation(ASwitch* Switch ,float TotalPowerConsumption)
{
	IElectricityInterface::SendOnSwitches_Implementation(Switch, TotalPowerConsumption);
	UpdateIncomingPowerConsumption();
	GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT("Recieved Data to Generator"));
}

void AGenerator::Interact_Implementation(AGameCharacter* PlayerCharacter)
{
	IInteract::Interact_Implementation(PlayerCharacter);
	
	if (bisGeneratorOn)
	{
		/*OFF Generator*/
		OffGenerator(); 
		GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT(" Generator Off"));
	}else
	{
		if (AvaliableGeneratorPower <= 0.0f) return; /* return if there is no Power*/
		/*On Generator*/
		OnGenerator();
		GEngine->AddOnScreenDebugMessage(-1 , 2.0f , FColor::Green , TEXT(" Generator ON"));
	}
	bisGeneratorOn = !bisGeneratorOn;
}

// Called every frame
void AGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

